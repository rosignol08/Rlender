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
    if(est_allume && Ombre){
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
    }else{
        return "";
    }
}

std::string LumiereOmbreNode::GetShadowBindCode(EditorContext& Les_variables){
    if(!(est_allume && Ombre) ) return "";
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
    if(!(est_allume && Ombre)) return "";
    std::stringstream code;
    code << "rlActiveTextureSlot(slot_" << nom << ");\n";
    code << "rlDisableTexture();\n";
    return code.str();
}

std::string LumiereOmbreNode::GetCleanupCode(){
    //nettoyage
    if(!Ombre) return "";
    std::stringstream code;
    code << "UnloadShadowmapRenderTexture(texture_ombre_" << nom << ");\n";
    return code.str();
}



SoleilNode::SoleilNode(){
    direction = {0.0f, -1.0f, 0.0f};
    position = {0.0f, 0.0f, 0.0f};
    couleur_lumiere = {1.0f, 1.0f, 1.0f};
    ombre_cam.projection = CAMERA_ORTHOGRAPHIC;
    ombre_cam.position = {0.0f, 0.0f, 0.0f};//ça va etre change apres mais oklm securite
    ombre_cam.fovy = 40.0f;
    ombre_cam.up = {0,1,0};
    if(Ombre){
        changement_shadowmap();
    }
}

//SoleilNode::~SoleilNode() {
//    UnloadShadowmapRenderTexture(texture_ombre);
//}

void SoleilNode::Update(EditorContext& variables){
    if (!est_allume) {
        //eteint puissance = 0
        variables.variables_globales["sunPower"] = 0.0f;
        return;
    }
    //maj direction
    Matrix matRot = QuaternionToMatrix(orientation);
    this->direction = Vector3Transform({ 0.0f, -1.0f, 0.0f }, matRot);
    
    //un sele soleil
    //variables uniques.
    variables.variables_globales["sunDirection"] = this->direction;
    variables.variables_globales["sunColor"] = this->couleur_lumiere;
    variables.variables_globales["sunPower"] = this->puissance;

    Vector3 dir_norm = Vector3Normalize(this->direction);
    
    this->ombre_cam.position = Vector3Scale(dir_norm, -20.0f); 
    
    this->ombre_cam.target = Vector3Zero(); 
    
    this->ombre_cam.fovy = 40.0f;
    if (fabs(dir_norm.x) < 0.001f && fabs(dir_norm.z) < 0.001f) {
        this->ombre_cam.up = Vector3{ 0.0f, 0.0f, -1.0f }; // On triche en mettant le Up sur Z
    } else {
        this->ombre_cam.up = Vector3{ 0.0f, 1.0f, 0.0f };  // Comportement normal
    }
}

void SoleilNode::Draw(EditorContext& variables){
    DrawSphereWires(position, 0.5f,16,16, YELLOW);
    //Matrix matRot = MatrixRotateXYZ(Vector3{ rotation.x * DEG2RAD, rotation.y * DEG2RAD, rotation.z * DEG2RAD });
    Matrix matRot   = QuaternionToMatrix(orientation);
    Vector3 direction_par_defaut = { 0.0f, -1.0f, 0.0f };
    this->direction = Vector3Transform(direction_par_defaut, matRot);
    float longueur_direction = Vector3Length(direction);
    if (longueur_direction > 0.001f) {
        
        Vector3 dir_norm = Vector3Normalize(direction);
        
        Vector3 fin_ligne = Vector3Add(position, Vector3Scale(dir_norm, 3.0f));

        DrawLine3D(position, fin_ligne, YELLOW);

        //boule pour indiquer la direction
        if (this->isSelected) {
            DrawSphereWires(fin_ligne, 0.2f, 8, 8, RED);
        }
    }
}

std::unique_ptr<SceneNode> SoleilNode::Cloner(){
    auto clone = std::make_unique<SoleilNode>(); //faut en cree un autre pour eviter les crash de mémoire
    clone->position = position;
    clone->taille = taille;
    clone->couleur_lumiere = couleur_lumiere;
    clone->couleur = couleur;
    clone->direction = direction;
    clone->puissance = puissance;
    clone->est_allume = est_allume;
    clone->isSelected = true;
    clone->Ombre = Ombre;
    clone->res_shadowmap = res_shadowmap;
    static unsigned int compteur_Soleil_clones = 0; //logiquement on a un compteur pour les clones
    clone->nom = this->nom + "_" + std::to_string(compteur_Soleil_clones); // nouveau nom
    compteur_Soleil_clones++;
    clone->changement_shadowmap();
    return clone;
}

std::string SoleilNode::GetUpdateCode(EditorContext& variables){
    std::stringstream code;
    //maj direction et couleur
    code << "    dir_" << nom << " = { " 
         << std::to_string(direction.x) << "f, " 
         << std::to_string(direction.y) << "f, " 
         << std::to_string(direction.z) << "f };\n";
    
    code << "    couleur_" << nom << " = { " 
         << std::to_string(couleur_lumiere.x) << "f, " 
         << std::to_string(couleur_lumiere.y) << "f, " 
         << std::to_string(couleur_lumiere.z) << "f };\n";

    //check les shaders enregistrés pour générer l'envoi vers chacun
    for (const auto& [nom_shader, shader_raylib] : variables.gestionnaire_shaders->dictionnaire_shaders) {
        std::string s_var = FormaterNomVariableShader(nom_shader);
        code << "    SetShaderValue(" << s_var << ", loc_dir_" << this->nom << "_" << s_var << ", &dir_" << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_col_" << this->nom << "_" << s_var << ", &couleur_" << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_pow_" << this->nom << "_" << s_var << ", &puissance_" << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
    }
    if(Ombre){
        code << "Vector3 dir_norm_"<< nom << " = Vector3Normalize(dir_" << nom << ");\n";
        code << "ombre_cam_" << nom << ".position = Vector3Scale(dir_norm_"<< nom <<", -20.0f);\n";
        code << "ombre_cam_" << nom << ".target = Vector3Zero();\n";
        code << "ombre_cam_" << nom << ".fovy = 40.0f;\n";
        code << "if (fabs(dir_norm_"<< nom <<".x) < 0.001f && fabs(dir_norm_"<< nom <<".z) < 0.001f) {ombre_cam_" << nom << ".up = Vector3{ 0.0f, 0.0f, -1.0f };}\n";
        code << "else{ombre_cam_" << nom << ".up = Vector3{ 0.0f, 1.0f, 0.0f };}\n";
    }

    return code.str();
}

std::string SoleilNode::GetDrawCode(){
    return "";
}

std::string SoleilNode::GetInitCode(EditorContext& variables){
    std::stringstream code;
    //on donne nos loc ? je sais pas si c'est pas dans le shader qu'on fait ça plutot
    code << "Vector3 dir_" << nom << "= Vector3{" << std::to_string(direction.x) <<"f,"<< std::to_string(direction.y) <<"f,"<< std::to_string(direction.z)<<"f};\n";
    code << "Vector3 couleur_" << nom << "= {" << std::to_string(couleur_lumiere.x) <<"f,"<< std::to_string(couleur_lumiere.y) <<"f,"<< std::to_string(couleur_lumiere.z)<<"f};\n";
    code << "float puissance_" << nom << " = " << std::to_string(puissance) <<"f;\n";
    if(Ombre){
        code << "int slot_" << nom << " = 6+"<< index_ombre <<";\n";
        code << "RenderTexture2D texture_ombre_" << nom << " = LoadShadowmapRenderTexture(" << std::to_string(res_shadowmap) << "," << std::to_string(res_shadowmap) << ");\n";
        code << "Camera3D ombre_cam_" << nom << " = {0};\n";
        code << "ombre_cam_" << nom <<".projection = CAMERA_ORTHOGRAPHIC;\n";
        code << "ombre_cam_" << nom <<".position = Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
        code << "ombre_cam_" << nom <<".fovy = 40.0f;\n";
        code << "Matrix lightViewProj_" << nom <<" = {0};\n";
    }
        //les locs pour chaque shader de la banque
        //std::string idx = std::to_string(this->index); pas besoin on en a qu'un seul soleil
        for (const auto& [nom_shader, _] : variables.gestionnaire_shaders->dictionnaire_shaders) {
            std::string s_var = FormaterNomVariableShader(nom_shader);

            code << "    int loc_dir_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"sunDirection\");\n";
            code << "    int loc_col_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"sunColor\");\n";
            code << "    int loc_pow_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"sunPower\");\n";
            if(Ombre){
                code << "    int loc_vp_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"lightVP\");\n";
                code << "    int loc_shadow_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"shadowMap\");\n";
            }
        }
        return code.str();
}

BoundingBox SoleilNode::GetBoiteCollision(){
    Vector3 min, max;
    BoundingBox ma_bounding_box;
    float rayon_selection = 0.5f;
    min.x = position.x - rayon_selection;
    min.y = position.y - rayon_selection;
    min.z = position.z - rayon_selection;
    max.x = position.x + rayon_selection;
    max.y = position.y + rayon_selection;
    max.z = position.z + rayon_selection;

    ma_bounding_box.min = min;
    ma_bounding_box.max = max;
    return ma_bounding_box;
}


///////////spotlight////////////
SpotNode::SpotNode(){
    direction = {0.0f, -1.0f, 0.0f};
    position = {0.0f, 1.0f, 0.0f};
    couleur_lumiere = {1.0f, 1.0f, 1.0f};
    taille = {1.0f, 1.0f, 1.0f};
    nom_uniform_vp = "lightVPSpot[" + std::to_string(index_spot) + "]";
    nom_uniform_shadow = "shadowMapSpot[" + std::to_string(index_spot) + "]";
    ombre_cam.projection = CAMERA_PERSPECTIVE;
    ombre_cam.position = {0.0f, 0.0f, 0.0f};//ça va etre change apres mais oklm securite
    ombre_cam.fovy = angle;
    ombre_cam.up = {0,1,0};
    near_ombre = 0.5f;
    far_ombre  = porte;
    changement_shadowmap();
}

//SpotNode::~SpotNode(){
//    UnloadShadowmapRenderTexture(texture_ombre);
//}


void SpotNode::Update(EditorContext& variables){
    if (!est_allume) {
        //eteint puissance = 0
        variables.variables_globales["spotPower[" + std::to_string(index_spot) + "]"] = 0.0f;
        return;
    }
    //maj direction
    Matrix matRot = QuaternionToMatrix(orientation);
    this->direction = Vector3Transform({ 0.0f, -1.0f, 0.0f }, matRot);

    //variables uniques
    variables.variables_globales["spotDirection[" + std::to_string(index_spot) + "]"] = this->direction;
    variables.variables_globales["spotColor[" + std::to_string(index_spot) + "]"] = this->couleur_lumiere;
    variables.variables_globales["spotPower[" + std::to_string(index_spot) + "]"] = this->puissance;
    variables.variables_globales["spotAngle[" + std::to_string(index_spot) + "]"] = this->angle;
    variables.variables_globales["spotPos[" + std::to_string(index_spot) + "]"] = this->position;
    variables.variables_globales["spotPorte[" + std::to_string(index_spot) + "]"] = this->porte;

    Vector3 dir_norm = Vector3Normalize(this->direction);
    
    this->ombre_cam.position = position;
    
    this->ombre_cam.target = Vector3Add(position, dir_norm);
    
    this->ombre_cam.fovy = angle;
    near_ombre = 0.5f;
    far_ombre  = porte;

    if (fabs(dir_norm.x) < 0.001f && fabs(dir_norm.z) < 0.001f) {
        this->ombre_cam.up = Vector3{ 0.0f, 0.0f, -1.0f }; //triche en mettant le Up sur Z
    } else {
        this->ombre_cam.up = Vector3{ 0.0f, 1.0f, 0.0f };  //comportement normal
    }
}

std::string SpotNode::GetDrawCode(){
    return "";
}

std::string SpotNode::GetInitCode(EditorContext& variables){
    std::stringstream code;
    code << "Vector3 spotdir_" << nom << "= Vector3{" << std::to_string(direction.x) <<"f,"<< std::to_string(direction.y) <<"f,"<< std::to_string(direction.z)<<"f};\n";
    code << "Vector3 spotpos_" << nom << "= Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
    code << "Vector3 spotcouleur_" << nom << "= {" << std::to_string(couleur_lumiere.x) <<"f,"<< std::to_string(couleur_lumiere.y) <<"f,"<< std::to_string(couleur_lumiere.z)<<"f};\n";
    code << "float spotpuissance_" << nom << " = " << std::to_string(puissance) <<"f;\n";
    code << "float spotangle_" << nom << " = " << std::to_string(angle) << "f;\n";
    code << "float spotporte_" << nom << " = " << std::to_string(porte) << "f;\n";
    if(Ombre){
        code << "int slot_" << nom << " = 6+"<< index_ombre <<";\n";
        code << "RenderTexture2D texture_ombre_" << nom << " = LoadShadowmapRenderTexture(" << std::to_string(res_shadowmap) << "," << std::to_string(res_shadowmap) << ");\n";
        code << "Camera3D ombre_cam_" << nom << " = {0};\n";
        code << "ombre_cam_" << nom <<".projection = CAMERA_PERSPECTIVE;\n";
        code << "ombre_cam_" << nom <<".position = Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
        code << "ombre_cam_" << nom <<".fovy = " << std::to_string(angle) << "f;\n";
        code << "ombre_cam_" << nom <<".target = Vector3Add(spotpos_" << nom << " + spotdir_" << nom << ";\n";
        code << "ombre_cam_" << nom <<".up =  Vector3{0.0f, 1.0f, 0.0f};\n";
        code << "Matrix lightViewProj_" << nom <<" = {0};\n";
    }
        //les locs pour chaque shader de la banque
        //std::string idx = std::to_string(this->index); pas besoin on en a qu'un seul soleil
        for (const auto& [nom_shader, _] : variables.gestionnaire_shaders->dictionnaire_shaders) {
            std::string s_var = FormaterNomVariableShader(nom_shader);

            code << "    int loc_spotdir_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotDirection\");\n";
            code << "    int loc_spotcol_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotColor\");\n";
            code << "    int loc_spotpow_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotPower\");\n";
            code << "    int loc_spotpos_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotPos\");\n";
            code << "    int loc_spotangle_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotAngle\");\n";
            code << "    int loc_spotporte_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotPorte\");\n";

            if(Ombre){
                code << "    int loc_vp_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"" << nom_uniform_vp << "\");\n";
                code << "    int loc_shadow_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"" << nom_uniform_shadow << "\");\n";
            }
        }
        return code.str();
}

std::string SpotNode::GetUpdateCode(EditorContext& variables){
    std::stringstream code;
    //maj direction position et couleur
    code << "    spotdir_" << nom << " = { " 
         << std::to_string(direction.x) << "f, "
         << std::to_string(direction.y) << "f, "
         << std::to_string(direction.z) << "f };\n";
    
    code << "    spotpos_" << nom << " = { " 
         << std::to_string(position.x) << "f, "
         << std::to_string(position.y) << "f, "
         << std::to_string(position.z) << "f };\n";

    code << "    spotcouleur_" << nom << " = { " 
         << std::to_string(couleur_lumiere.x) << "f, "
         << std::to_string(couleur_lumiere.y) << "f, "
         << std::to_string(couleur_lumiere.z) << "f };\n";

    code << "    spotangle_" << nom << " = " << std::to_string(angle) <<"f;\n";
    code << "    spotporte_" << nom << " = " << std::to_string(porte) <<"f;\n";
    

    //check les shaders enregistrés pour générer l'envoi vers chacun
    for (const auto& [nom_shader, shader_raylib] : variables.gestionnaire_shaders->dictionnaire_shaders) {
        std::string s_var = FormaterNomVariableShader(nom_shader);
        code << "    SetShaderValue(" << s_var << ", loc_spotdir_" << this->nom << "_" << s_var << ", &spotdir_" << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotpos_" << this->nom << "_" << s_var << ", &spotpos_" << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotcol_" << this->nom << "_" << s_var << ", &spotcouleur_" << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotpow_" << this->nom << "_" << s_var << ", &spotpuissance_" << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotangle_" << this->nom << "_" << s_var << ", &spotangle_" << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotporte_" << this->nom << "_" << s_var << ", &spotporte_" << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
    }
    if(Ombre){
        code << "Vector3 dir_norm_"<< nom << " = Vector3Normalize(spotdir_" << nom << ");\n";
        code << "ombre_cam_" << nom << ".position = Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
        code << "ombre_cam_" << nom << ".target = Vector3Zero();\n";
        code << "ombre_cam_" << nom << ".fovy = " << std::to_string(angle) << "f;\n";
        code << "if (fabs(dir_norm_"<< nom <<".x) < 0.001f && fabs(dir_norm_"<< nom <<".z) < 0.001f) {ombre_cam_" << nom << ".up = Vector3{ 0.0f, 0.0f, -1.0f };}\n";
        code << "else{ombre_cam_" << nom << ".up = Vector3{ 0.0f, 1.0f, 0.0f };}\n";
    }

    return code.str();
}

BoundingBox SpotNode::GetBoiteCollision(){
    Vector3 min, max;
    BoundingBox ma_bounding_box;
    float rayon_selection = 0.5f;
    min.x = position.x - rayon_selection;
    min.y = position.y - rayon_selection;
    min.z = position.z - rayon_selection;
    max.x = position.x + rayon_selection;
    max.y = position.y + rayon_selection;
    max.z = position.z + rayon_selection;

    ma_bounding_box.min = min;
    ma_bounding_box.max = max;
    return ma_bounding_box;
}

void SpotNode::Draw(EditorContext& variables){
    //Matrix matRot = MatrixRotateXYZ(Vector3{ rotation.x * DEG2RAD, rotation.y * DEG2RAD, rotation.z * DEG2RAD });
    Matrix matRot   = QuaternionToMatrix(orientation);
    
    direction = Vector3Transform(Vector3{0.0f, -1.0f, 0.0f}, matRot);
    Vector3 dir = Vector3Normalize(direction);

    float longueur = fminf(porte, 5.0f);
    float rayon = longueur * tanf(angle * 0.5f * DEG2RAD);

    //base cone
    Vector3 centre = Vector3Add(position, Vector3Scale(dir, longueur));

    //vecteurs perpendiculaires dir
    Vector3 ref = (fabsf(dir.y) > 0.99f) ? Vector3{1, 0, 0} : Vector3{0, 1, 0};
    Vector3 u = Vector3Normalize(Vector3CrossProduct(dir, ref));
    Vector3 v = Vector3CrossProduct(dir, u);

    const int segments = 24;
    Vector3 precedent = Vector3Add(centre, Vector3Scale(u, rayon));
    for (int i = 1; i <= segments; i++) {
        float a = (2.0f * PI * i) / segments;
        Vector3 p = Vector3Add(centre,
            Vector3Add(Vector3Scale(u, cosf(a) * rayon), Vector3Scale(v, sinf(a) * rayon)));
        DrawLine3D(precedent, p, YELLOW); // cercle base
        if (i % 6 == 0) DrawLine3D(position, p, YELLOW); //sommet
        precedent = p;
    }

    //axe central
    DrawLine3D(position, centre, isSelected ? RED : ColorAlpha(YELLOW, 0.5f));//vilain mais osef c'est du draw
    DrawSphereWires(position, 0.15f, 8, 8, YELLOW);
}

std::unique_ptr<SceneNode> SpotNode::Cloner(){
    auto clone = std::make_unique<SpotNode>(); //faut en cree un autre pour eviter les crash de mémoire
    clone->position = position;
    clone->angle = angle;
    clone->angle_interieur = angle_interieur;
    clone->porte = porte;
    clone->taille = taille;
    clone->couleur_lumiere = couleur_lumiere;
    clone->couleur = couleur;
    clone->direction = direction;
    clone->puissance = puissance;
    clone->est_allume = est_allume;
    clone->isSelected = true;
    clone->Ombre = Ombre;
    clone->res_shadowmap = res_shadowmap;
    static unsigned int compteur_Spot_clones = 0; //logiquement on a un compteur pour les clones
    clone->nom = this->nom + "_" + std::to_string(compteur_Spot_clones); // nouveau nom
    compteur_Spot_clones++;
    clone->changement_shadowmap();//securite pour shadowmap
    return clone;
}

///////////////////Area Light

AreaLightNode::AreaLightNode() {
    taille = {2.0f, 0.1f, 1.0f};
    position = {0.0f, 2.0f, 0.0f};
    direction = {0.0f, -1.0f, 0.0f};
    rotation = {180.0f, 90.0f, 90.0f};
    right = {1.0f,  0.0f, 0.0f};
    up = {0.0f,  0.0f, 1.0f};
    couleur_lumiere = {1.0f, 1.0f, 1.0f};
    index_area = 0;//init par défaut ?
    porte = 1.0f;
    Ombre = false; //aucune shadow map allouée ni exportée
    texture_ombre.id = 0;
    nom = "AreaLightNode";
    surface = LoadModelFromMesh(GenMeshPlane(1.0f, 1.0f, 1, 1));
    //surface = LoadModelFromMesh(GenMeshPlane(taille.x, taille.y, 2, 2));//2 encodé en dur mais on s'en fou
}

AreaLightNode::~AreaLightNode() {
    if (surface.meshCount > 0) {
        UnloadModel(surface);
    }
}

std::string AreaLightNode::GetDrawCode(){
    return "";
}

std::string AreaLightNode::GetInitCode(EditorContext& variables){return "";}
std::string AreaLightNode::GetUpdateCode(EditorContext& variables){return "";}

void AreaLightNode::Draw(EditorContext& variables){
    //Matrix matScale = MatrixScale(taille.x, 1.0f, taille.z);
    //Matrix matFlip  = MatrixRotateX(180.0f * DEG2RAD);
    //Matrix matRot   = MatrixRotateXYZ({ rotation.x * DEG2RAD, rotation.y * DEG2RAD, rotation.z * DEG2RAD });

    //surface.transform = MatrixMultiply(MatrixMultiply(matScale, matFlip), matRot);
    Matrix matScale = MatrixScale(taille.x, 1.0f, taille.z);
    Matrix matFlip  = MatrixRotateX(180.0f * DEG2RAD);
    Matrix matRot   = QuaternionToMatrix(orientation);

    surface.transform = MatrixMultiply(MatrixMultiply(matScale, matFlip), matRot);
    
    Color couleurEmissive = est_allume
        ? Color{ (unsigned char)(couleur_lumiere.x * 255.0f),
                 (unsigned char)(couleur_lumiere.y * 255.0f),
                 (unsigned char)(couleur_lumiere.z * 255.0f), 255 }
        : BLACK;
    DrawModel(surface, position, 1.0f, couleurEmissive);
}

BoundingBox AreaLightNode::GetBoiteCollision(){
    Vector3 min, max;
    BoundingBox ma_bounding_box;
    float rayon_selection = 0.5f;
    min.x = position.x - rayon_selection;
    min.y = position.y - rayon_selection;
    min.z = position.z - rayon_selection;
    max.x = position.x + rayon_selection;
    max.y = position.y + rayon_selection;
    max.z = position.z + rayon_selection;

    ma_bounding_box.min = min;
    ma_bounding_box.max = max;
    return ma_bounding_box;
}

void AreaLightNode::changement_shadowmap(){}


std::unique_ptr<SceneNode> AreaLightNode::Cloner(){
    auto clone = std::make_unique<AreaLightNode>(); //faut en cree un autre pour eviter les crash de mémoire
    clone->position = position;
    clone->porte = porte;
    clone->taille = taille;
    clone->rotation = rotation;
    clone->orientation = orientation;
    clone->couleur_lumiere = couleur_lumiere;
    clone->couleur = couleur;
    clone->direction = direction;
    clone->puissance = puissance;
    clone->est_allume = est_allume;
    clone->isSelected = true;
    clone->Ombre = Ombre;
    clone->res_shadowmap = res_shadowmap;
    static unsigned int compteur_area_clones = 0; //logiquement on a un compteur pour les clones
    clone->nom = this->nom + "_" + std::to_string(compteur_area_clones); // nouveau nom
    compteur_area_clones++;
    return clone;
}


void AreaLightNode::Update(EditorContext& variables){
    if (variables.compteur_area_light >= 4) return;
    int idx = variables.compteur_area_light;
    this->index_area = idx;
    variables.compteur_area_light++;

    if (!est_allume) {
        //eteint puissance = 0
        variables.variables_globales["areaPower[" + std::to_string(idx) + "]"] = 0.0f;
        return;
    }
    //ancienne version de base
    //Matrix matRot = MatrixRotateXYZ({ rotation.x * DEG2RAD, rotation.y * DEG2RAD, rotation.z * DEG2RAD });
    //this->direction = Vector3Transform({ 0.0f, -1.0f, 0.0f }, matRot);
    //this->right     = Vector3Transform({ 1.0f,  0.0f, 0.0f }, matRot);
    //this->up        = Vector3Transform({ 0.0f,  0.0f, 1.0f }, matRot);

    Matrix matRot = QuaternionToMatrix(orientation);
    this->direction = Vector3Transform({ 0.0f, -1.0f, 0.0f }, matRot);
    this->right     = Vector3Transform({ 1.0f,  0.0f, 0.0f }, matRot);
    this->up        = Vector3Transform({ 0.0f,  0.0f, 1.0f }, matRot);

    std::string iStr = std::to_string(idx);
    //variables uniques
    variables.variables_globales["areaDirection[" + iStr + "]"] = this->direction;
    variables.variables_globales["areaRight[" + iStr + "]"] = this->right;
    variables.variables_globales["areaUp[" + iStr + "]"] = this->up;
    variables.variables_globales["areaTaille[" + iStr + "]"] = Vector2{ this->taille.x, this->taille.z };
    variables.variables_globales["areaColor[" + iStr + "]"] = this->couleur_lumiere;
    variables.variables_globales["areaPower[" + iStr + "]"] = this->puissance;
    variables.variables_globales["areaPos[" + iStr + "]"] = this->position;
    variables.variables_globales["areaPorte[" + iStr + "]"] = this->porte;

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