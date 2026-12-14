#include "SceneNode.h"

std::string SceneNode::GetInitCode(EditorContext& variables){
    return "";
}

std::string SceneNode::GetDrawCode(){
    return "";
}

std::unique_ptr<SceneNode> SceneNode::Cloner(){
    return nullptr;
}

std::string SceneNode::GetCleanupCode(){
    return "";
}

void SceneNode::SetRotationEuler(Vector3 anglesDeg) {
    rotation = anglesDeg;
    Quaternion qx = QuaternionFromAxisAngle({1.0f, 0.0f, 0.0f}, anglesDeg.x * DEG2RAD);
    Quaternion qy = QuaternionFromAxisAngle({0.0f, 1.0f, 0.0f}, anglesDeg.y * DEG2RAD);
    Quaternion qz = QuaternionFromAxisAngle({0.0f, 0.0f, 1.0f}, anglesDeg.z * DEG2RAD);
    orientation = QuaternionNormalize(QuaternionMultiply(qz, QuaternionMultiply(qy, qx)));
}

void SceneNode::AppliquerRotationDelta(Vector3 deltaDeg) {
    if (fabsf(deltaDeg.x) > 0.0001f) {
        Quaternion qx = QuaternionFromAxisAngle({1.0f, 0.0f, 0.0f}, deltaDeg.x * DEG2RAD);
        orientation = QuaternionMultiply(qx, orientation);
    }
    if (fabsf(deltaDeg.y) > 0.0001f) {
        Quaternion qy = QuaternionFromAxisAngle({0.0f, 1.0f, 0.0f}, deltaDeg.y * DEG2RAD);
        orientation = QuaternionMultiply(qy, orientation);
    }
    if (fabsf(deltaDeg.z) > 0.0001f) {
        Quaternion qz = QuaternionFromAxisAngle({0.0f, 0.0f, 1.0f}, deltaDeg.z * DEG2RAD);
        orientation = QuaternionMultiply(qz, orientation);
    }
    orientation = QuaternionNormalize(orientation);
    // On ne touche pas à `rotation` ici : ImGui garde ses propres valeurs de slider
}

void SceneNode::AppliquerVariablesGlobales(EditorContext& variables, Shader shader_cible){
    int loc = 0; //pour les locs
    static int cpt = 0;
    for(auto & [nom,valeur] : variables.variables_globales){
        loc = GetShaderLocation(shader_cible, nom.c_str());
        if(!(cpt %50)){

            //std::cout << "nom : "<< nom<< std::endl;
            //std::cout << "loc : "<< loc << std::endl;
        }
        cpt++;
        if(loc != -1){
            //on ouvre le variant dans "valeur"
            //std::cout << "loc : "<< loc << std::endl;
            if(std::holds_alternative<int>(valeur)){
                //si la valeur est int
                int la_valeur = std::get<int>(valeur);
                SetShaderValue(shader_cible, loc, &la_valeur, SHADER_UNIFORM_INT);
                //std::cout << "valeur trouve : int loc : " << loc << std::endl;
            }else if(std::holds_alternative<float>(valeur)){
                //si la valeur est float
                float la_valeur = std::get<float>(valeur);
                SetShaderValue(shader_cible,loc, &la_valeur,SHADER_UNIFORM_FLOAT);
                //std::cout << "valeur trouve : float loc : " << loc << std::endl;
            }else if(std::holds_alternative<Vector2>(valeur)){
                //si la valeur est Vector2
                Vector2 la_valeur = std::get<Vector2>(valeur);
                SetShaderValue(shader_cible,loc, &la_valeur,SHADER_UNIFORM_VEC2);
                //std::cout << "valeur trouve : Vector2 loc : " << loc << std::endl;
            }else if(std::holds_alternative<Vector3>(valeur)){
                //si la valeur est Vector3
                Vector3 la_valeur = std::get<Vector3>(valeur);
                SetShaderValue(shader_cible,loc, &la_valeur,SHADER_UNIFORM_VEC3);
                
            }else if(std::holds_alternative<Vector4>(valeur)){
                //si la valeur est Vector4
                Vector4 la_valeur = std::get<Vector4>(valeur);
                SetShaderValue(shader_cible,loc, &la_valeur,SHADER_UNIFORM_VEC4);
                //std::cout << "valeur trouve : Vector4 loc : " << loc << std::endl;
            }else if(std::holds_alternative<Matrix>(valeur)){//on a besoin de faire ça ou on fait else ?
                Matrix la_valeur = std::get<Matrix>(valeur);
                SetShaderValueMatrix(shader_cible,loc,la_valeur);
                //std::cout << "valeur trouve : Matrix loc : " << loc << std::endl;
            }else{
                //erreur on a pas le type ?
                continue;
            }
        }else{
            continue;
        }
    }
}

std::string SceneNode::FormaterNomVariableShader(const std::string& nomBrut) {
    std::string nomNettoye = nomBrut;
    
    //faut enlever "Shader_" ou "shader_" si c'est là
    if (nomNettoye.rfind("Shader_", 0) == 0) nomNettoye = nomNettoye.substr(7);
    if (nomNettoye.rfind("shader_", 0) == 0) nomNettoye = nomNettoye.substr(7);
    
    //minuscules pour coherence
    for (char &c : nomNettoye) c = std::tolower(c);

    //return un nom unique et propre : "shader_defaut"
    return "shader_" + nomNettoye;
}

std::string FormaterNomModele(const std::string& chemin) {
    std::string base = std::filesystem::path(chemin).stem().string(); //"voiture.obj" -> "voiture"
    for (char& c : base) {
        unsigned char uc = static_cast<unsigned char>(c);
        c = std::isalnum(uc) ? static_cast<char>(std::tolower(uc)) : '_';
    }
    return "model_" + base;
}

//pour les lumières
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
    if (target.id > 0)
    {
        // NOTE: Depth texture/renderbuffer is automatically
        // queried and deleted before deleting framebuffer
        rlUnloadFramebuffer(target.id);
    }
}