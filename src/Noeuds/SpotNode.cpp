#include "SpotNode.h"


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

void SpotNode::Update(EditorContext& variables){
    if (index_spot < 0) return;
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
    variables.variables_globales["spotShadowIndex[" + std::to_string(index_spot) + "]"] = this->index_ombre;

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

std::string SpotNode::GetInitCode(EditorContext& variables){
    //calcul si on a le spot allumé ou pas
    float puissance_export = 0.0f;
    if(est_allume){
        puissance_export = puissance;
    }

    //pour l'id de l'ombre
    int shadowIdx = Ombre ? index_ombre : -1;
    std::stringstream code;

    code << "Vector3 spotdir_" << nom << "= Vector3{" << std::to_string(direction.x) <<"f,"<< std::to_string(direction.y) <<"f,"<< std::to_string(direction.z)<<"f};\n";
    code << "Vector3 spotpos_" << nom << "= Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
    code << "Vector3 spotcouleur_" << nom << "= {" << std::to_string(couleur_lumiere.x) <<"f,"<< std::to_string(couleur_lumiere.y) <<"f,"<< std::to_string(couleur_lumiere.z)<<"f};\n";
    code << "float spotpuissance_" << nom << " = " << std::to_string(puissance_export) <<"f;\n";
    code << "float spotangle_" << nom << " = " << std::to_string(angle) << "f;\n";
    code << "float spotporte_" << nom << " = " << std::to_string(porte) << "f;\n";
    code << "int spotshadow_" << nom << " = " << shadowIdx << ";\n";
    if(Ombre && index_ombre >= 0){
        code << "int slot_" << nom << " = 7 +"<< index_ombre <<";\n"; //6 c'est pour le soleil
        code << "RenderTexture2D texture_ombre_" << nom << " = LoadShadowmapRenderTexture(" << std::to_string(res_shadowmap) << "," << std::to_string(res_shadowmap) << ");\n";
        code << "Camera3D ombre_cam_" << nom << " = {0};\n";
        code << "ombre_cam_" << nom <<".projection = CAMERA_PERSPECTIVE;\n";
        code << "ombre_cam_" << nom <<".position = Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
        code << "ombre_cam_" << nom <<".fovy = " << std::to_string(angle) << "f;\n";
        code << "ombre_cam_" << nom <<".target = Vector3Add(spotpos_" << nom << ", spotdir_" << nom << ");\n";
        code << "ombre_cam_" << nom <<".up =  Vector3{0.0f, 1.0f, 0.0f};\n";
        code << "Matrix lightViewProj_" << nom <<" = {0};\n";
    }
        //les locs pour chaque shader de la banque
        for (const auto& [nom_shader, _] : variables.gestionnaire_shaders->dictionnaire_shaders) {
            std::string s_var = FormaterNomVariableShader(nom_shader);
            int idx = index_spot;
            code << "    int loc_spotshadow_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotShadowIndex[" << idx << "]\");\n";
            code << "    int loc_spotdir_"    << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotDirection["   << idx << "]\");\n";
            code << "    int loc_spotcol_"    << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotColor["       << idx << "]\");\n";
            code << "    int loc_spotpow_"    << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotPower["       << idx << "]\");\n";
            code << "    int loc_spotpos_"    << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotPos["         << idx << "]\");\n";
            code << "    int loc_spotangle_"  << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotAngle["       << idx << "]\");\n";
            code << "    int loc_spotporte_"  << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"spotPorte["       << idx << "]\");\n";

            if(Ombre && index_ombre >= 0){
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
    
    //calcul si on a le spot allumé ou pas
    float puissance_export = 0.0f;
    if(est_allume){
        puissance_export = puissance;
    }
    code << "    spotpuissance_" << nom << " = " << std::to_string(puissance_export) << "f;\n";


    //check les shaders enregistrés pour générer l'envoi vers chacun
    for (const auto& [nom_shader, shader_raylib] : variables.gestionnaire_shaders->dictionnaire_shaders) {
        std::string s_var = FormaterNomVariableShader(nom_shader);
        code << "    SetShaderValue(" << s_var << ", loc_spotdir_"    << this->nom << "_" << s_var << ", &spotdir_"       << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotpos_"    << this->nom << "_" << s_var << ", &spotpos_"       << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotcol_"    << this->nom << "_" << s_var << ", &spotcouleur_"   << this->nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotpow_"    << this->nom << "_" << s_var << ", &spotpuissance_" << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotangle_"  << this->nom << "_" << s_var << ", &spotangle_"     << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotporte_"  << this->nom << "_" << s_var << ", &spotporte_"     << this->nom << ", SHADER_UNIFORM_FLOAT);\n";
        code << "    SetShaderValue(" << s_var << ", loc_spotshadow_" << this->nom << "_" << s_var << ", &spotshadow_"    << this->nom << ", SHADER_UNIFORM_INT);\n";
    }
    if(Ombre && index_ombre >= 0){
        code << "Vector3 dir_norm_"<< nom << " = Vector3Normalize(spotdir_" << nom << ");\n";
        code << "ombre_cam_" << nom << ".position = Vector3{" << std::to_string(position.x) <<"f,"<< std::to_string(position.y) <<"f,"<< std::to_string(position.z)<<"f};\n";
        code << "ombre_cam_" << nom << ".target = Vector3Add(ombre_cam_" << nom << ".position, dir_norm_" << nom << ");\n";
        code << "ombre_cam_" << nom << ".fovy = " << std::to_string(angle) << "f;\n";
        code << "if (fabs(dir_norm_"<< nom <<".x) < 0.001f && fabs(dir_norm_"<< nom <<".z) < 0.001f) {ombre_cam_" << nom << ".up = Vector3{ 0.0f, 0.0f, -1.0f };}\n";
        code << "else{ombre_cam_" << nom << ".up = Vector3{ 0.0f, 1.0f, 0.0f };}\n";
    }

    return code.str();
}

std::string SpotNode::GetDrawCode(){
    return "";
}

/*
doublon dans LumièreNode
std::string SpotNode::GetCleanupCode(){
    if(Ombre && index_ombre >= 0){
        std::stringstream code; 
        code <<  "    UnloadShadowmapRenderTexture(texture_ombre_" << nom << ");\n";
        return code.str();
    }
    return "";
}
*/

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
