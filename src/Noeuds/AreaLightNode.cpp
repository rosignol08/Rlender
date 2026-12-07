#include "AreaLightNode.h"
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

std::string AreaLightNode::GetDrawCode() {
    std::stringstream code;
    Vector3 axe;
    float angleRad;
    QuaternionToAxisAngle(orientation, &axe, &angleRad);

    
    unsigned char r = 0;
    unsigned char g = 0;
    unsigned char b = 0;
    if(est_allume){//une seule condition aulieu de 3
        (unsigned char)(couleur_lumiere.x * 255.0f);
        (unsigned char)(couleur_lumiere.y * 255.0f);
        (unsigned char)(couleur_lumiere.z * 255.0f);
    }

    code << "    {\n";
    code << "        Matrix matScale_" << nom << " = MatrixScale(" << std::to_string(taille.x) << "f, 1.0f, " << std::to_string(taille.z) << "f);\n";
    code << "        Matrix matFlip_"  << nom << " = MatrixRotateX(180.0f * DEG2RAD);\n";
    code << "        Matrix matRot_"   << nom << " = MatrixRotate(Vector3{" << std::to_string(axe.x) << "f, " << std::to_string(axe.y) << "f, " << std::to_string(axe.z) << "f}, " << std::to_string(angleRad) << "f);\n";
    code << "        surface_" << nom << ".transform = MatrixMultiply(MatrixMultiply(matScale_" << nom << ", matFlip_" << nom << "), matRot_" << nom << ");\n";
    code << "        DrawModel(surface_" << nom << ", areapos_" << nom << ", 1.0f, Color{" << (int)r << ", " << (int)g << ", " << (int)b << ", 255});\n";
    code << "    }\n";
    return code.str();
}

std::string AreaLightNode::GetInitCode(EditorContext& variables){
    //calcul si on a le spot allumé ou pas
    float puissance_export = 0.0f;
    if(est_allume){
        puissance_export = puissance;
    }

    std::stringstream code;
    code << "Vector3 areadir_"     << nom << " = Vector3{" << std::to_string(direction.x) << "f," << std::to_string(direction.y) <<"f,"<< std::to_string(direction.z) << "f};\n";
    code << "Vector3 areapos_"     << nom << " = Vector3{" << std::to_string(position.x)  << "f," << std::to_string(position.y)  <<"f,"<< std::to_string(position.z)  << "f};\n";
    code << "Vector3 arearight_"   << nom << " = Vector3{" << std::to_string(right.x)     << "f," << std::to_string(right.y)     <<"f,"<< std::to_string(right.z)     << "f};\n";
    code << "Vector3 areaup_"      << nom << " = Vector3{" << std::to_string(up.x)        << "f," << std::to_string(up.y)        <<"f,"<< std::to_string(up.z)        << "f};\n";
    code << "Vector3 areataille_"  << nom << " = Vector3{" << std::to_string(taille.x)    << "f," << std::to_string(taille.y)    <<"f};\n";
    code << "Vector3 areacoul_" << nom << " = Vector3{" << std::to_string(couleur_lumiere.x) << "f," << std::to_string(couleur_lumiere.y) <<"f,"<< std::to_string(couleur_lumiere.z)<<"f};\n";
    code << "float areapuissance_" << nom << " = "         << std::to_string(puissance_export)  << "f;\n";
    code << "float areaporte_"     << nom << " = "         << std::to_string(porte)             << "f;\n";
    
    code << "Model surface_" << nom << "= LoadModelFromMesh(GenMeshPlane(1.0f, 1.0f, 1, 1));\n";
    
    //les locs pour chaque shader de la banque
    for (const auto& [nom_shader, _] : variables.gestionnaire_shaders->dictionnaire_shaders) {
        std::string s_var = FormaterNomVariableShader(nom_shader);
        int idx = index_area;
        code << "    int loc_areadir_"       << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaDirection[" << idx << "]\");\n";
        code << "    int loc_areapos_"       << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaPos["       << idx << "]\");\n";
        code << "    int loc_arearight_"     << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaRight["     << idx << "]\");\n";
        code << "    int loc_areaup_"        << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaUp["        << idx << "]\");\n";
        code << "    int loc_areataille_"    << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaTaille["    << idx << "]\");\n";
        code << "    int loc_areacoul_"      << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaColor["     << idx << "]\");\n";
        code << "    int loc_areapuissance_" << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaPower["     << idx << "]\");\n";
        code << "    int loc_areaporte_"     << nom << "_" << s_var << " = GetShaderLocation(" << s_var << ", \"areaPorte["     << idx << "]\");\n";
    }
    return code.str();
}

std::string AreaLightNode::GetUpdateCode(EditorContext& variables){
    //calcul si on a la lumière allumé ou pas
    float puissance_export = 0.0f;
    if(est_allume){
        puissance_export = puissance;
    }
    std::stringstream code;
    //maj direction position et couleur
    code << "    areadir_"   << nom << " = { " << std::to_string(direction.x) << "f, " << std::to_string(direction.y) << "f, " << std::to_string(direction.z) << "f };\n";
    code << "    areapos_"   << nom << " = { " << std::to_string(position.x)  << "f, " << std::to_string(position.y)  << "f, " << std::to_string(position.z)  << "f };\n";
    code << "    arearight_" << nom << " = { " << std::to_string(right.x)     << "f, " << std::to_string(right.y)     << "f, " << std::to_string(right.z)     << "f };\n";
    code << "    areaup_"    << nom << " = { " << std::to_string(up.x)        << "f, " << std::to_string(up.y)        << "f, " << std::to_string(up.z)        << "f };\n";
    code << "    areataille_"  << nom << " = { " << std::to_string(taille.x)    << "f, " << std::to_string(taille.z)    << "f };\n";
    code << "    areacoul_"  << nom << " = { " << std::to_string(couleur_lumiere.x) << "f, " << std::to_string(couleur_lumiere.y) << "f, " << std::to_string(couleur_lumiere.z) << "f };\n";
    code << "    areapower_" << nom << " = " << std::to_string(puissance_export) << "f;\n";
    code << "    areaporte_" << nom << " = " << std::to_string(porte) << "f;\n";

    //check les shaders enregistrés pour générer l'envoi vers chacun
    for (const auto& [nom_shader, shader_raylib] : variables.gestionnaire_shaders->dictionnaire_shaders) {
        std::string s_var = FormaterNomVariableShader(nom_shader);
        code << "    SetShaderValue(" << s_var << ", loc_areadir_"    << nom << "_" << s_var << ", &areadir_"    << nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_areapos_"    << nom << "_" << s_var << ", &areapos_"    << nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_arearight_"  << nom << "_" << s_var << ", &arearight_"  << nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_areaup_"     << nom << "_" << s_var << ", &areaup_"     << nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_areataille_" << nom << "_" << s_var << ", &areataille_" << nom << ", SHADER_UNIFORM_VEC2);\n";
        code << "    SetShaderValue(" << s_var << ", loc_areacoul_"   << nom << "_" << s_var << ", &areacoul_"   << nom << ", SHADER_UNIFORM_VEC3);\n";
        code << "    SetShaderValue(" << s_var << ", loc_areapower_"  << nom << "_" << s_var << ", &areapower_"  << nom << ", SHADER_UNIFORM_FLOAT);\n";
        code << "    SetShaderValue(" << s_var << ", loc_areaporte_"  << nom << "_" << s_var << ", &areaporte_"  << nom << ", SHADER_UNIFORM_FLOAT);\n";
    }
    return code.str();
}

std::string AreaLightNode::GetCleanupCode() {
    return "    UnloadModel(surface_" + nom + ");\n";
}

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
    this->index_area = idx;//maj id de l'area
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