#include "MaterialManager.h"


ManagerMateriel::ManagerMateriel(){
    Image img_blanche = GenImageColor(1, 1, WHITE);
    Texture2D texture_par_defaut = LoadTextureFromImage(img_blanche);
    UnloadImage(img_blanche);
    int id = ManagerMateriel::CreerMateriau("Materiau_Defaut");
    DataMateriel* mat_defaut = GetMateriau(id);
    if (mat_defaut){
        mat_defaut->textureAlbedo = texture_par_defaut;
    }
}
ManagerMateriel::~ManagerMateriel(){
    NettoyerTout();
}

int ManagerMateriel::CreerMateriau(const std::string& nom) {
    DataMateriel nouveau_mat(nom);
    //taille actuelle comme identifiant
    nouveau_mat.identifiant = liste_materiaux.size(); 
    
    liste_materiaux.push_back(nouveau_mat);
    return nouveau_mat.identifiant;
}

DataMateriel* ManagerMateriel::GetMateriau(int id) {
    for (auto& elem : liste_materiaux) {
        if (elem.identifiant == id) {
            return &elem;
        }
    }
    return nullptr;
}
DataMateriel* ManagerMateriel::GetMateriau(const std::string& nom){
    for(auto & elem : liste_materiaux) {
        if(elem.nom == nom){
            return &elem;
        }
    }
    return nullptr;
}

void ManagerMateriel::ChargerTextureAlbedo(int id, const std::string& cheminFichier) {
        DataMateriel* mat = GetMateriau(id);
        if (mat) {
            // Si une texture existait déjà, on la décharge pour éviter les fuites de VRAM
            if (mat->textureAlbedo.id != 0) {
                UnloadTexture(mat->textureAlbedo);
            }
            mat->textureAlbedo = LoadTexture(cheminFichier.c_str());
            std::cout << "Texture chargee pour le materiau : " << mat->nom << std::endl;
            mat->chemins_textures["albedo"] = cheminFichier;
        }
    }

void ManagerMateriel::NettoyerTout() {
    for (auto& mat : liste_materiaux) {
        if (mat.textureAlbedo.id != 0) {
            UnloadTexture(mat.textureAlbedo);
            mat.textureAlbedo = { 0 };
        }
    }
    liste_materiaux.clear();
}
void ManagerMateriel::Nettoyer_Materiau(int id){
    for (auto it = liste_materiaux.begin(); it != liste_materiaux.end(); ++it) {
        
        if (it->identifiant == id) {
            UnloadTexture(it->textureAlbedo);
            liste_materiaux.erase(it);
            break; 
        }
    }
}

std::vector<DataMateriel>& ManagerMateriel::GetTousLesMateriaux() { return liste_materiaux; }

// DataMateriel