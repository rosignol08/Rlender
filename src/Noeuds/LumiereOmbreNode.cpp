#include "LumiereOmbreNode.h"

LumiereOmbreNode::LumiereOmbreNode(){
    res_shadowmap = 1024;//valeur par defaut on a plus besoin de la valeur générale dans utils.h
    //texture_ombre = LoadShadowmapRenderTexture(res_shadowmap,res_shadowmap); plus faire ça par défaut
    texture_ombre.id = 0;
    emetOmbre = false;
    recoitOmbre = false;
}

LumiereOmbreNode::~LumiereOmbreNode(){
    //destructeur
    UnloadShadowmapRenderTexture(texture_ombre);
    texture_ombre = {};
}

void LumiereOmbreNode::changement_shadowmap(){
    // si Ombre est vrai et que texture_ombre.id == 0 : créer ;
    // si Ombre est vrai et que la résolution a changé : recréer ;
    // si Ombre est faux et que texture_ombre.id != 0 : décharger et remettre à {}.
    //reallocation texture shadow map
    if(Ombre){
        if(texture_ombre.id == 0){
            texture_ombre = LoadShadowmapRenderTexture(res_shadowmap,res_shadowmap);
        }else{
            UnloadShadowmapRenderTexture(texture_ombre);
            texture_ombre = LoadShadowmapRenderTexture(res_shadowmap,res_shadowmap);
        }
    }else if(texture_ombre.id != 0){
        UnloadShadowmapRenderTexture(texture_ombre);
        texture_ombre = {};
        texture_ombre.id = 0;
    }
}

void LumiereOmbreNode::BindShadowEditeur(EditorContext& variables, int& slotTexture){
    if (!(est_allume && Ombre) || texture_ombre.id == 0) return;
    if (slotTexture >= 16) return;//securité si on depasse le nb de textures
    rlActiveTextureSlot(slotTexture);
    rlEnableTexture(texture_ombre.depth.id);
    for (auto& [nom_shader, shader] : variables.gestionnaire_shaders->dictionnaire_shaders) {
        int locVP = GetShaderLocation(shader, nom_uniform_vp.c_str());
        int locSM = GetShaderLocation(shader, nom_uniform_shadow.c_str());
        if (locVP != -1 && locSM != -1) {
            SetShaderValueMatrix(shader, locVP, lightViewProj);
            SetShaderValue(shader, locSM, &slotTexture, SHADER_UNIFORM_INT);
        }
    }
    slotTexture++;
}


void LumiereOmbreNode::GenererOmbreEditeur(EditorContext& variables, std::vector<std::unique_ptr<SceneNode>>& noeuds) {
    if (!(est_allume && Ombre) || texture_ombre.id == 0) {return;}

    BeginTextureMode(texture_ombre);
    ClearBackground(WHITE);
    rlSetClipPlanes(near_ombre, far_ombre);
    BeginMode3D(ombre_cam);

    Matrix lightView = GetCameraMatrix(ombre_cam);
    Matrix lightProj = rlGetMatrixProjection();
    lightViewProj = MatrixMultiply(lightView, lightProj);

    rlEnableBackfaceCulling();
    rlSetCullFace(RL_CULL_FACE_FRONT);
    for (auto& objet : noeuds) {
        if (objet->emetOmbre) objet->Draw(variables);
    }
    rlSetCullFace(RL_CULL_FACE_BACK);

    EndMode3D();
    rlSetClipPlanes(0.05, 4000.0);
    EndTextureMode();
}

std::string LumiereOmbreNode::GetShadowPassCode(EditorContext& Les_variables, std::string Liste_rendu_ombre){
    std::stringstream code;
    if(!(est_allume && Ombre) || index_ombre < 0){return"";}
    else{
        code << "BeginTextureMode(texture_ombre_" << nom << ");\n";
        code << "ClearBackground(WHITE); // Le blanc = profondeur maximale (loin)\n";
        code << "rlSetClipPlanes(" << std::to_string(near_ombre) << ", " << std::to_string(far_ombre) << ");\n";
        code << "BeginMode3D(ombre_cam_" << nom << ");\n";

        code << "Matrix lightView_"<< nom <<" = GetCameraMatrix(ombre_cam_" << nom << ");\n";
        code << "Matrix lightProj_"<< nom <<" = rlGetMatrixProjection(); \n";
        
        code << "lightViewProj_" << nom << " = MatrixMultiply(lightView_"<< nom <<", lightProj_"<< nom <<");\n";
        code << "rlEnableBackfaceCulling();\n";
        code << "rlSetCullFace(RL_CULL_FACE_FRONT);\n";
        code << Liste_rendu_ombre;
        code << "rlSetCullFace(RL_CULL_FACE_BACK);\n";
        

        code << "EndMode3D();\n";
        code << "rlSetClipPlanes(0.05, 4000.0);\n";
        code << "EndTextureMode();\n";
        // après EndTextureMode :
        for (const auto& [nom_shader, _] : Les_variables.gestionnaire_shaders->dictionnaire_shaders) {
            std::string s_var = FormaterNomVariableShader(nom_shader);
            code << "SetShaderValueMatrix(" << s_var << ", loc_vp_" << nom << "_" << s_var
                 << ", lightViewProj_" << nom << ");\n";
        }
        return code.str();
    }
}

std::string LumiereOmbreNode::GetShadowBindCode(EditorContext& Les_variables){
    if(!(est_allume && Ombre) || index_ombre < 0) return "";
    std::stringstream code;
    code << "rlActiveTextureSlot(slot_" << nom << ");\n";
    code << "rlEnableTexture(texture_ombre_" << nom << ".depth.id);\n";
    for (const auto& [nom_shader, _] : Les_variables.gestionnaire_shaders->dictionnaire_shaders) {
        std::string s_var = FormaterNomVariableShader(nom_shader);
        code << "SetShaderValue(" << s_var << ", loc_shadow_" << nom << "_" << s_var
             << ", &slot_" << nom << ", SHADER_UNIFORM_INT);\n";
    }
    return code.str();
}

std::string LumiereOmbreNode::GetShadowUnbindCode(){
    if(!(est_allume && Ombre) || index_ombre < 0) return "";
    std::stringstream code;
    code << "rlActiveTextureSlot(slot_" << nom << ");\n";
    code << "rlDisableTexture();\n";
    return code.str();
}

std::string LumiereOmbreNode::GetCleanupCode(){
    //nettoyage
    if(!Ombre || index_ombre < 0) return "";
    std::stringstream code;
    code << "UnloadShadowmapRenderTexture(texture_ombre_" << nom << ");\n";
    return code.str();
}

RenderTexture2D LoadShadowmapRenderTexture(int width, int height){
    RenderTexture2D target = { 0 };

    target.id = rlLoadFramebuffer(); // Load an empty framebuffer
    target.texture.width = width;
    target.texture.height = height;

    if (target.id > 0){
        rlEnableFramebuffer(target.id);

        // Create depth texture
        // NOTE: No need a color texture attachment for the shadowmap
        target.depth.id = rlLoadTextureDepth(width, height, false);
        target.depth.width = width;
        target.depth.height = height;
        target.depth.format = 19; // DEPTH_COMPONENT_24BIT?
        target.depth.mipmaps = 1;

        // Attach depth texture to FBO
        rlFramebufferAttach(target.id, target.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);

        // Check if fbo is complete with attachments (valid)
        if (rlFramebufferComplete(target.id)) TRACELOG(LOG_INFO, "FBO: [ID %i] Framebuffer object created successfully", target.id);

        rlDisableFramebuffer();
    }
    else TRACELOG(LOG_WARNING, "FBO: Framebuffer object can not be created");

    return target;
}

// Unload shadowmap render texture from GPU memory (VRAM)
void UnloadShadowmapRenderTexture(RenderTexture2D target){
    if (target.id > 0){
        // NOTE: Depth texture/renderbuffer is automatically
        // queried and deleted before deleting framebuffer
        rlUnloadFramebuffer(target.id);
    }
}