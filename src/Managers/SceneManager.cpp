#include "SceneManager.h"

//#include <GL/gl.h>

void SceneManager::CapturerClesTransformSelection() {
    if (noeudSelectionne.empty()) return;
    SceneNode* sel = noeudSelectionne[0];
    float t = clip_actif.temps_actuel;

    clip_actif.ObtenirOuCreerPiste(sel->nom, ProprieteAnimable::Position).AjouterCleVec3(t, sel->position);
    clip_actif.ObtenirOuCreerPiste(sel->nom, ProprieteAnimable::Rotation).AjouterCleQuat(t, sel->orientation);
    clip_actif.ObtenirOuCreerPiste(sel->nom, ProprieteAnimable::Taille).AjouterCleVec3(t, sel->taille);
}

void SceneManager::MettreAJourAnimation() {
    if (!clip_actif.en_lecture) return;

    clip_actif.temps_actuel += GetFrameTime();
    if (clip_actif.temps_actuel > clip_actif.duree) {
        if (clip_actif.boucle && clip_actif.duree > 0.0f) {
            clip_actif.temps_actuel = std::fmod(clip_actif.temps_actuel, clip_actif.duree);
        } else {
            clip_actif.temps_actuel = clip_actif.duree;
            clip_actif.en_lecture = false;
        }
    }
    clip_actif.Appliquer(sceneNodes);
}


void SceneManager::GenererOmbres(EditorContext& variables) {
    for (auto& noeud : sceneNodes) {
        noeud->GenererOmbreEditeur(variables, sceneNodes);
    }
}

//////////////fonction template faite pas gemini pour trier et gerer les lumières eteintes ou pas
static float GetPorteeLumiere(const LightNode* lum) { return lum->intensite; }
template <typename T>
static float GetPorteeLumiere(const T* lum) { return lum->porte; }

template <typename T>
static std::vector<T*> CollecterLumieresActives( const std::vector<std::unique_ptr<SceneNode>>& nodes, const std::string& typeCible, Vector3 camPos, int maxActives, float margeVue = 30.0f){
    struct Candidat {
        T* ptr;
        float distSq;
    };
    std::vector<Candidat> candidats;

    for (const auto& n : nodes) {
        if (n->GetType() == typeCible) {
            T* lum = static_cast<T*>(n.get());
            if (!lum->est_allume || lum->puissance <= 0.0f) continue;

            float dSq = Vector3DistanceSqr(camPos, lum->position);
            float maxDist = GetPorteeLumiere(lum) + margeVue;
            if (dSq <= maxDist * maxDist) {
                candidats.push_back({ lum, dSq });
            }
        }
    }

    std::sort(candidats.begin(), candidats.end(), [](const Candidat& a, const Candidat& b) {
        return a.distSq < b.distSq;
    });

    std::vector<T*> resultat;
    int count = std::min((int)candidats.size(), maxActives);
    resultat.reserve(count);
    for (int i = 0; i < count; i++) {
        resultat.push_back(candidats[i].ptr);
    }
    return resultat;
}
///////////////////////////////////////////

//une boucle qui parcours les noeuds et les dessines chacuns
void SceneManager::DrawScene(EditorContext& variables, bool drawGizmos){
    int slotTexture = 6; //pour pas écraser les textures (Albedo = 0, Normal = 1, etc.)
    //debug
    //int maxUnits = 0;
    //glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxUnits);
    //TraceLog(LOG_INFO, "Unites de texture : %d", maxUnits);
    for (auto& noeud : sceneNodes) {
        
        //SOLEIL ou spot
        noeud->BindShadowEditeur(variables, slotTexture);//si c'est un spot ou autre il le fait sinon il skip
        
        //OMNILIGHT (Point Light -> Texture Cubemap) //TODO à surcharger pour adapter
        if (noeud->GetType() == "LightNode") {
            LightNode* omni = static_cast<LightNode*>(noeud.get());
            
            if (omni->est_allume && omni->Ombre) {
                rlActiveTextureSlot(slotTexture);
                
                // rlEnableTextureCubemap(omni->texture_ombre.depth.id); // Fonction OpenGL spécifique
                rlEnableTexture(omni->texture_ombre.id); //avant implémentation Cubemap

                if (variables.gestionnaire_shaders != nullptr) {
                    Shader shader = variables.gestionnaire_shaders->dictionnaire_shaders["Shader_defaut"];
                    
                    std::string locName = "shadowCubeMap[" + std::to_string(omni->index) + "]";
                    int locShadowCube = GetShaderLocation(shader, locName.c_str());
                    SetShaderValue(shader, locShadowCube, &slotTexture, SHADER_UNIFORM_INT);
                    
                    std::string locPosName = "lightPos[" + std::to_string(omni->index) + "]";
                    int locPos = GetShaderLocation(shader, locPosName.c_str());
                    SetShaderValue(shader, locPos, &omni->position, SHADER_UNIFORM_VEC3);
                }
                slotTexture++;
            }
        }
    }

    //rendu scene
    //pour parcourir tous les noeuds a dessiner faut boucler sur la liste par reference pas copie
    for(auto& noeud : sceneNodes) {
        noeud->Draw(variables);//->parce que faut aller acceder à la fonction de l'objet pointée par noeud
    }

    //clean
    for (int i = 6; i < slotTexture; i++) {
        rlActiveTextureSlot(i);
        rlDisableTexture();
    }
    rlActiveTextureSlot(0);
    if(drawGizmos){
        //si on est pas en mode preview
        std::vector<SceneNode*> selection = GetSelection();
        if(!selection.empty()){
            for(const auto & element : selection){//const parce qu'on le change pas
                if (element == nullptr) continue;
                rlPushMatrix();
                rlMultMatrixf(MatrixToFloat(element->GetMatriceMonde()));
                DrawBoundingBox(element->GetBoiteLocale(), GREEN);
                rlPopMatrix();
            }
        }
    }
    return;
}

void SceneManager::Update(Camera3D& camera_editeur, EditorContext& variables){
    const int MAX_LIGHTS_ACTIVES = 32;
    const int MAX_SPOTS_ACTIFS   = 32;
    const int MAX_AREAS_ACTIVES  = 32;
    const int MAX_OMBRES_SPOTS   = 4;//pas plus psk on a pas assez de sampler2D sur les bébé gpu :(
    MettreAJourAnimation();//les anims
    variables.variables_globales["sunPower"] = 0.0f;
    variables.variables_globales["temps"] = (float)GetTime(); //normalement c'est un double mais osef
    variables.variables_globales["viewPos"] = camera_editeur.position;//le point de vue de la vraie camera
    
    for (auto& n : sceneNodes) {
        std::string type = n->GetType();
        if (type == "LightNode") static_cast<LightNode*>(n.get())->index = -1;
        else if (type == "AreaLightNode") static_cast<AreaLightNode*>(n.get())->index_area = -1;
        else if (type == "SpotNode") {
            SpotNode* s = static_cast<SpotNode*>(n.get());
            s->index_spot  = -1;
            s->index_ombre = -1;
        }            
    }
        //tri et index des pointlight
        auto lumieres = CollecterLumieresActives<LightNode>(sceneNodes, "LightNode", camera_editeur.position, MAX_LIGHTS_ACTIVES);
        for(int i = 0; i < (int)lumieres.size(); ++i){
            lumieres[i]->index = i;//les MAX_LIGHTS_ACTIVES lumieres les plus proches
        }
        variables.variables_globales["LightCount"] = (int)lumieres.size();

        //la meme pour les arealight
        auto areas = CollecterLumieresActives<AreaLightNode>(sceneNodes, "AreaLightNode", camera_editeur.position, MAX_AREAS_ACTIVES);
        for (int i = 0; i < (int)areas.size(); i++) {
            areas[i]->index_area = i;
        }
        variables.variables_globales["areaLightCount"] = (int)areas.size();

        //et la meme pour les spot
        auto spots = CollecterLumieresActives<SpotNode>(sceneNodes, "SpotNode", camera_editeur.position, MAX_SPOTS_ACTIFS);
        int compteur_ombres = 0;
        for (int i = 0; i < (int)spots.size(); i++) {
            spots[i]->index_spot = i;
            variables.variables_globales["spotPower[" + std::to_string(i) + "]"] = 0.0f;
            if(spots[i]->Ombre && compteur_ombres < MAX_OMBRES_SPOTS){
                spots[i]->index_ombre = compteur_ombres;
                spots[i]->nom_uniform_vp = "lightVPSpot[" + std::to_string(compteur_ombres) + "]";
                spots[i]->nom_uniform_shadow = "shadowMapSpot[" + std::to_string(compteur_ombres) + "]";
                compteur_ombres++;
            }
        }
    variables.variables_globales["spotCount"] = (int)spots.size();

    //les obj    
    for(auto& noeud : sceneNodes) {
        //std::cout << "maj neoud " << noeud->GetType() << std::endl;
        noeud->Update(variables);
    }
}

//ça ajoute un cube simplement
void SceneManager::AjouterCube(){
    //static unsigned int compteur_cube = 0;//TODO checker si c'est une bonne idée de l'initialiser à 0 à chaque fois
    unsigned int compteur_cube = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Cube_" + std::to_string(compteur_cube);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_cube++;
                break;
            }
        }
    }
    //on fait comme ça : sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

void SceneManager::AjouterSphere(){
    unsigned int compteur_sphere = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Sphere_" + std::to_string(compteur_sphere);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_sphere++;
                break;
            }
        }
    }
    //on fait comme ça : sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.push_back(std::make_unique<SphereNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

void SceneManager::AjouterPlan(){
    unsigned int compteur_plan = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Plan_" + std::to_string(compteur_plan);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_plan++;
                break;
            }
        }
    }
    //on fait comme ça : sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.push_back(std::make_unique<PlaneNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

void SceneManager::AjouterCylindre(){
    unsigned int compteur_cyl = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Cylindre_" + std::to_string(compteur_cyl);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_cyl++;
                break;
            }
        }
    }
    //on fait comme ça : sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.push_back(std::make_unique<CylinderNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}


void SceneManager::AjouterCone(){
    unsigned int compteur_Cone = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Cone_" + std::to_string(compteur_Cone);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_Cone++;
                break;
            }
        }
    }
    //on fait comme ça : sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.push_back(std::make_unique<ConeNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

//ça ajoute une light simplement
void SceneManager::AjouterLight(){
    unsigned int compteur_light = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Light_" + std::to_string(compteur_light);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_light++;
                break;
            }
        }
    }
    //on fait comme ça :
    sceneNodes.push_back(std::make_unique<LightNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

void SceneManager::AjouterSoleil(){
    unsigned int compteur_Soleil = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Soleil_" + std::to_string(compteur_Soleil);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_Soleil++;
                break;
            }
        }
    }
    //on fait comme ça :
    sceneNodes.push_back(std::make_unique<SoleilNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

void SceneManager::AjouterSpot(){
    unsigned int compteur_Spot = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Spot_" + std::to_string(compteur_Spot);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_Spot++;
                break;
            }
        }
    }
    //on fait comme ça :
    sceneNodes.push_back(std::make_unique<SpotNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

void SceneManager::AjouterArea(){
    unsigned int compteur_Area = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Area_" + std::to_string(compteur_Area);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_Area++;
                break;
            }
        }
    }
    //on fait comme ça :
    sceneNodes.push_back(std::make_unique<AreaLightNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}


//idem pour une caméra3D
void SceneManager::AjouterCamera3D(){
    static unsigned int compteur = 0;//TODO checker si c'est une bonne idée de l'initialiser à 0 à chaque fois
    sceneNodes.push_back(std::make_unique<CameraNode>());
    std::string nom_ancien = sceneNodes.back()->nom; //pour eviter les appels recurent chiant
    std::string identifiant = "_" + std::to_string(compteur);//un numéro de compteur
    sceneNodes.back()->nom = nom_ancien + identifiant; //nouveau nom c'est une concaténation des 2 chaines
    sceneNodes.back()->isSelected = true;
    compteur++;
}

//idem pour une caméra2D
void SceneManager::AjouterCamera2D(){
    static unsigned int compteur = 0;//TODO checker si c'est une bonne idée de l'initialiser à 0 à chaque fois
    sceneNodes.push_back(std::make_unique<Camera2DNode>());
    std::string nom_ancien = sceneNodes.back()->nom; //pour eviter les appels recurent chiant
    std::string identifiant = "_" + std::to_string(compteur);//un numéro de compteur
    sceneNodes.back()->nom = nom_ancien + identifiant; //nouveau nom c'est une concaténation des 2 chaines
    sceneNodes.back()->isSelected = true;
    compteur++;
}

void SceneManager::AjouterModele(){
    unsigned int compteur_modele = 0;
    bool nom_deja_pris = true;
    std::string nom_test;
    while(nom_deja_pris == true){
        nom_deja_pris = false;//je dit que de base on a un bon nom
        nom_test = "Modele_" + std::to_string(compteur_modele);
        for(const auto & elem : sceneNodes){
            if(elem->nom == nom_test){
                nom_deja_pris = true;
                compteur_modele++;
                break;
            }
        }
    }
    //on fait comme ça : sceneNodes.push_back(std::make_unique<CubeNode>());
    sceneNodes.push_back(std::make_unique<ModeleNode>());
    sceneNodes.back()->nom = nom_test; //nouveau nom
    SetSelection(sceneNodes.back().get());
}

//pour enlever un noeud de la liste TODO faut faire attention à la mémoire
void SceneManager::SupprimerSelection(){
    //on doit utiliser le pointeur
    for (auto it = sceneNodes.begin(); it != sceneNodes.end(); ) {
        if ((*it)->isSelected) {
            it = sceneNodes.erase(it); //delete et récupère le nouvel itérateur valide
        } else {
            ++it;
        }
    }
    noeudSelectionne.clear();
}

std::vector<SceneNode*> SceneManager::GetSelection(){
    return noeudSelectionne;
}

void SceneManager::Deselectionne(){
    //ça vide touts les noeuds selectioné
    for(auto & noeud : sceneNodes){
        if(noeud->isSelected){
            //on déséléctionne
            noeud->isSelected = false;
        }
    }
    noeudSelectionne.clear();
}

void SceneManager::SetSelection(SceneNode* noeud){
    //faut d'abord que je deselectionne
    Deselectionne();
    //ensuite on selectione le nouveau
    if (noeud != nullptr) {//check de securite
        noeud->isSelected = true;
        noeudSelectionne.push_back(noeud);
    }
}

void SceneManager::ToggleSelection(SceneNode* noeud){
    if(noeud == nullptr){
        return;
    }
    //cherche dans le vecteur si le noeud y es
    auto it = std::find(noeudSelectionne.begin(), noeudSelectionne.end(), noeud);

    //si trouvé
    if (it != noeudSelectionne.end()){
        noeud->isSelected = false; //eteint
        noeudSelectionne.erase(it); //delete çe noeud
    }else{
        //sinon on l'as pas trouve donc il etait pas selectione
        noeud->isSelected = true; //allume
        noeudSelectionne.push_back(noeud); //ajoute à la liste
    }
}

const std::vector<std::unique_ptr<SceneNode>>& SceneManager::GetNodes() const{
    return sceneNodes;
}


void SceneManager::AjouterNoeud(std::unique_ptr<SceneNode> nouveau_noeud) {
    sceneNodes.push_back(std::move(nouveau_noeud));
}

void SceneManager::SupprimerNoeud(SceneNode* cible){
    auto efface = std::remove_if(sceneNodes.begin(), sceneNodes.end(), [cible](const std::unique_ptr<SceneNode>& noeud){ return noeud.get() == cible; });
    sceneNodes.erase(efface, sceneNodes.end());
}


void SceneManager::Gerer_pointeur(Camera3D camera_editeur){
    //raycasting
    if (ImGuizmo::IsOver()) return;
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !ImGui::GetIO().WantCaptureMouse){
        Ray rayon = GetScreenToWorldRay(GetMousePosition(), camera_editeur);
        SceneNode* objetTouche = nullptr;
        float distanceMin = 999999.0f;
        //recherche de qui collisionne sa bounding box avec le rayon de la souris
        for(auto & element : GetNodes()){
            //localité spatiale normalement ça devrait etre optimisé par le compilo donc pas besoin de initialiser avant la boucle
            RayCollision collision = GetRayCollisionBox(rayon,element->GetBoiteCollision());
            if(collision.hit && collision.distance < distanceMin){
                //si c'est bon on met à jour
                objetTouche = element.get();
                distanceMin = collision.distance;
            }
        }

        //check si on a une selection
        if(objetTouche != nullptr){
            if(IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)){
                ToggleSelection(objetTouche);
            }else{
                SetSelection(objetTouche);
            }
        } else {
            // SI ON CLIQUE DANS LE VIDE
            if (!IsKeyDown(KEY_LEFT_CONTROL) && !IsKeyDown(KEY_RIGHT_CONTROL)){
                Deselectionne();
            }
        }
    }
}

void SceneManager::ViderScene() {
    Deselectionne(); //clear la sélection avant
    sceneNodes.clear();
}