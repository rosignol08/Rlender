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