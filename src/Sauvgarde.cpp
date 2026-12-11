#include "Sauvgarde.h"
#include "Managers/SceneManager.h"
#include <fstream>
#include <iostream>
#include "json.hpp"
/*
fonction utilitaire pour enregistrer un flux de char dans un fichier sur le disque dur
on a besoin du nom du fichier à sauvgarder et du contenu à mettre dedans
TODO : voir si faut donner juste le nom ou l'arborescence ici
*/
void Exporter(std::string nom_fichier,std::string contenu){
    std::fstream mon_fichier;
    //mon_fichier.open(nom_fichier, std::ios::trunc);//pour effacer
    //if(!mon_fichier){
    //    std::cerr << "ERREUR : je peut pas ouvir le fichier " << std::endl;
    //}
    //mon_fichier.close();
    //ensuite on réécrit dedans maintenant qu'il est vide
    mon_fichier.open(nom_fichier, std::ios::out);//pour ecrire
    if(!mon_fichier){
        std::cerr << "ERREUR : je peut pas ouvir le fichier " << std::endl;
    }else{
        //si tout est nikel on peut ecrire dedans
        mon_fichier << contenu;
    }
    mon_fichier.close();
}


//ça remplis les variables parametre par les info du fichier config.json
void ChargerConfig(Parametres& config){
    std::ifstream file("config.json");
    if (!file) {
        std::cerr << "Erreur : problème à l'ouverture du fichier config.json" << std::endl;
        return;
    }
    nlohmann::json config_json;
    file >> config_json; //on met le fichier dans le json et on le parse
    if (config_json.contains("seuil_sauvegarde")) {
        config.limiteSauvgarde = config_json["seuil_sauvegarde"].get<float>();
    }
    if (config_json.contains("ecran")){
        config.Plein_ecran = config_json["ecran"].get<int>();
    }
    if (config_json.contains("largeur")) {
        config.screenWidth = config_json["largeur"].get<int>();
        std::cout << "enregistrement taille :" << config.screenWidth << std::endl;
    }
    if (config_json.contains("hauteur")) {
        config.screenHeight = config_json["hauteur"].get<int>();
        std::cout << "enregistrement hauteur :" << config.screenHeight << std::endl;
    }
}

int Cree_Fichier(std::string nom_fichier){
    std::fstream my_file;
	my_file.open(nom_fichier, std::ios::out);
	if (!my_file) {
		std::cout << "DEBUG : fichier pas cree";
	}
	else {
		std::cout << "DEBUG : fichier cree";
		my_file.close(); 
	}
	return 0;
}

void SauvegarderConfig(const Parametres& config){
    std::ofstream file("config.json");
    if (!file) {
        std::cerr << "Erreur : impossible de créer config.json" << std::endl;
        return; //return pour stop si erreur
    }
    //si on a le fichier nikel on ecrit dedans
    nlohmann::json config_json;
    config_json["seuil_sauvegarde"] = config.limiteSauvgarde;
    config_json["ecran"] = config.Plein_ecran;
    config_json["largeur"] = config.screenWidth;
    config_json["hauteur"] = config.screenHeight;
    file << std::setw(4) << config_json;
    file.close();
}


void SceneManager::SauvegarderProjet(std::string cheminFichier) {
    //check si on a l'extention json ou pas dans le nom
    if (cheminFichier.length() < 5 || cheminFichier.substr(cheminFichier.length() - 5) != ".json") {
        cheminFichier += ".json";
    }
    nlohmann::json projet_json;
    
    // On crée un tableau JSON pour stocker notre liste de noeuds
    projet_json["noeuds"] = nlohmann::json::array();

    for (auto &noeud : sceneNodes) {
        SceneNode* actuel = noeud.get();
        std::string type_noeud = actuel->GetType();
        //objet JSON temporaire pour ce noeud là
        nlohmann::json noeud_json;
        noeud_json["type"] = type_noeud;
        noeud_json["nom"] = actuel->nom;

        //les Vector3 de Raylib en tableaux JSON = [x, y, z]
        noeud_json["position"] = { actuel->position.x, actuel->position.y, actuel->position.z };
        noeud_json["rotation"] = { actuel->rotation.x, actuel->rotation.y, actuel->rotation.z };
        noeud_json["orientation"] = { actuel->orientation.x, actuel->orientation.y, actuel->orientation.z, actuel->orientation.w };
        noeud_json["taille"]   = { actuel->taille.x, actuel->taille.y, actuel->taille.z };
        noeud_json["id_materiau"] = actuel->id_materiau;
        noeud_json["emetOmbre"] = actuel->emetOmbre;
        noeud_json["recoitOmbre"] = actuel->recoitOmbre;
        //idem pour la couleur
        noeud_json["couleur"]  = { actuel->couleur.r, actuel->couleur.g, actuel->couleur.b, actuel->couleur.a };
        if(type_noeud == "camera3D"){
            CameraNode* cam = dynamic_cast<CameraNode*>(actuel);//faut dire que le noeud peut etre une camera
            if (cam != nullptr) {
                //si c'est une camera faut enregistrer les autre valeurs spécifiques
                //vu que c'est une camera faut aussi stoquer les info de la camera
                noeud_json["target"] = { cam->target.x, cam->target.y, cam->target.z };
                noeud_json["fovy"] = cam->fovy;
                noeud_json["mode_camera"] = cam->mode_camera;
                noeud_json["projetction_cam"] = cam->projetction_cam;
            }
        }
        else if(type_noeud == "camera2D"){
            Camera2DNode* cam = dynamic_cast<Camera2DNode*>(actuel);//faut dire que le noeud peut etre une camera
            if (cam != nullptr) {
                noeud_json["zoom_camera"] = cam->zoom_camera;
            }
        }
        //si c'est une lumière :
        else if(type_noeud == "SoleilNode"){
            SoleilNode* sol = dynamic_cast<SoleilNode*>(actuel);//faut dire que le noeud peut etre un soleil
            if (sol != nullptr) {
                noeud_json["couleur_lumiere"] = {sol->couleur_lumiere.x,sol->couleur_lumiere.y,sol->couleur_lumiere.z};
                noeud_json["puissance_lumiere"] = sol->puissance;
                noeud_json["est_allume"] = sol->est_allume;
                noeud_json["ombre_active"] = sol->Ombre;
                noeud_json["res_shadowmap"] = sol->res_shadowmap;
                noeud_json["near_ombre"] = sol->near_ombre;
                noeud_json["far_ombre"] = sol->far_ombre;
            }
        }
        else if(type_noeud == "SpotNode"){
            SpotNode* spot = dynamic_cast<SpotNode*>(actuel);//faut dire que le noeud peut etre un soleil
            if (spot != nullptr) {
                noeud_json["couleur_lumiere"] = {spot->couleur_lumiere.x,spot->couleur_lumiere.y,spot->couleur_lumiere.z};
                noeud_json["puissance_lumiere"] = spot->puissance;
                noeud_json["est_allume"] = spot->est_allume;
                noeud_json["ombre_active"] = spot->Ombre;
                noeud_json["res_shadowmap"] = spot->res_shadowmap;
                noeud_json["near_ombre"] = spot->near_ombre;
                noeud_json["far_ombre"] = spot->far_ombre;
                noeud_json["porte"] = spot->porte;
                noeud_json["angle"] = spot->angle;
                noeud_json["angle_interieur"] = spot->angle_interieur;
            }
        }
        else if(type_noeud == "AreaLightNode"){
            AreaLightNode* area = dynamic_cast<AreaLightNode*>(actuel);//faut dire que le noeud peut etre un soleil
            if (area != nullptr) {
                noeud_json["couleur_lumiere"] = {area->couleur_lumiere.x,area->couleur_lumiere.y,area->couleur_lumiere.z};
                noeud_json["puissance_lumiere"] = area->puissance;
                noeud_json["est_allume"] = area->est_allume;
                noeud_json["porte"] = area->porte;
            }
        }
        else if (type_noeud == "LightNode") {
            LightNode* lumiere = dynamic_cast<LightNode*>(actuel);
            if (lumiere != nullptr) {
                noeud_json["puissance_lumiere"] = lumiere->puissance;
                noeud_json["couleur_lumiere"] = {lumiere->couleur_lumiere.x,lumiere->couleur_lumiere.y,lumiere->couleur_lumiere.z};
                noeud_json["est_allume"] = lumiere->est_allume;
                noeud_json["intensite_lumiere"] = lumiere->intensite;//rayon d'atténuation
            }
        }
        else if(type_noeud == "ModeleNode"){
            ModeleNode* modele = dynamic_cast<ModeleNode*>(actuel);
            if(modele != nullptr){
                noeud_json["chemin_modele"] = modele->chemin_modele;
            }
        }
        else if(type_noeud == "CubeNode"){
            //CubeNode* cube = dynamic_cast<CubeNode*>(actuel);//ça sert à rien de cast vu qu'il a rien de special le cube
        }
        else if(type_noeud == "SphereNode"){
            SphereNode* sphere = dynamic_cast<SphereNode*>(actuel);
            if(sphere != nullptr){
                noeud_json["rayon"] = sphere->rayon;
                noeud_json["slices"] = sphere->slices;
                noeud_json["ring"] = sphere->ring;
            }
        }
        else if(type_noeud == "PlaneNode"){
            PlaneNode* plan = dynamic_cast<PlaneNode*>(actuel);
            if(plan != nullptr){
                noeud_json["width"] = plan->width;
                noeud_json["length"] = plan->length;
                noeud_json["resX"] = plan->resX;
                noeud_json["resZ"] = plan->resZ;
            }
        }
        else if(type_noeud == "CylinderNode"){
            CylinderNode* cyl = dynamic_cast<CylinderNode*>(actuel);
            if(cyl != nullptr){
                noeud_json["radius"] = cyl->radius;
                noeud_json["height"] = cyl->height;
                noeud_json["slices"] = cyl->slices;
            }
        }
        else if(type_noeud == "ConeNode"){
            ConeNode* cone = dynamic_cast<ConeNode*>(actuel);
            if(cone != nullptr){
                noeud_json["radius"] = cone->radius;
                noeud_json["height"] = cone->height;
                noeud_json["slices"] = cone->slices;
            }
        }
        else{continue;}
        //ajout du noeud à la sauvgarde du projet
        projet_json["noeuds"].push_back(noeud_json);
    }
    projet_json["materiaux"] = nlohmann::json::array();
    for(auto & materiel : banque_materiaux.GetTousLesMateriaux()){
        nlohmann::json materiel_json;//materiel temporaire
        materiel_json["identifiant"] = materiel.identifiant;
        materiel_json["nom"] = materiel.nom;

        materiel_json["couleurAlbedo"] = {materiel.couleurAlbedo.r,materiel.couleurAlbedo.g,materiel.couleurAlbedo.b,materiel.couleurAlbedo.a};
        nlohmann::json textures_json = nlohmann::json::object();

        for(auto const& [type, chemin] : materiel.chemins_textures){
            textures_json[type] = chemin; 
            // ça créera par exemple : "albedo": "assets/bois.png"
        }
        materiel_json["chemins_textures"] = textures_json;
        //pour le shader
        //Il faut ajouter "std::string nom_shader;" dans la struct DataMateriel
        materiel_json["nom_shader_actuel"] = materiel.nom_shader_actuel;
        projet_json["materiaux"].push_back(materiel_json);
        
    }

    std::ofstream file(cheminFichier);
    if (!file) {
        std::cerr << "Erreur : problème à l'ouverture du fichier " << cheminFichier << std::endl;
        return;
    }

    //std::setw(4) pour l'indentations. 
    file << std::setw(4) << projet_json << std::endl;
    file.close();
    
    std::cout << "Projet sauvegarde avec succes dans : " << cheminFichier << std::endl;
}

//vide la scene actuelle et remplis avec le json lu
void SceneManager::ChargerProjet(std::string cheminFichier){
    std::ifstream file(cheminFichier);
    if (!file) {
        std::cerr << "Erreur : problème à l'ouverture du fichier " << cheminFichier << std::endl;
        return;
    }

    nlohmann::json projet_json;
    try {
        file >> projet_json; //on parse le fichier en mémoire avant d'écraser la scène
    } catch (const nlohmann::json::parse_error& erreur) {
        std::cerr << "Erreur : fichier JSON invalide pour " << cheminFichier << " (" << erreur.what() << ")" << std::endl;
        file.close();
        return;
    }
    file.close();

    if (!projet_json.is_object() || !projet_json.contains("noeuds") || !projet_json["noeuds"].is_array()) {
        std::cerr << "Erreur : structure JSON invalide pour " << cheminFichier << std::endl;
        return;
    }

    banque_materiaux.NettoyerTout();
    if (projet_json.contains("materiaux") && projet_json["materiaux"].is_array()){
        for (auto& element_json : projet_json["materiaux"]) {
            if (!element_json.is_object()) {
                continue;
            }

            DataMateriel * pointeur_element = banque_materiaux.GetMateriau(banque_materiaux.CreerMateriau(element_json["nom"]));
            pointeur_element->identifiant = element_json["identifiant"];
            pointeur_element->couleurAlbedo.r = element_json["couleurAlbedo"][0];
            pointeur_element->couleurAlbedo.g = element_json["couleurAlbedo"][1];
            pointeur_element->couleurAlbedo.b = element_json["couleurAlbedo"][2];
            pointeur_element->couleurAlbedo.a = element_json["couleurAlbedo"][3];

            pointeur_element->chemins_textures = element_json["chemins_textures"];
            pointeur_element->nom_shader_actuel = element_json["nom_shader_actuel"];

        }
        for(auto & elem : banque_materiaux.GetTousLesMateriaux()){
            //load toutes les textures
            for (auto & kv : elem.chemins_textures) {
                if (!kv.second.empty()) {
                    banque_materiaux.ChargerTextureAlbedo(elem.identifiant, kv.second);
                }
            }
            if (elem.textureAlbedo.id == 0) {//ça recree la texture de base 1X1
                Image img_blanche = GenImageColor(1, 1, WHITE);
                elem.textureAlbedo = LoadTextureFromImage(img_blanche);
                UnloadImage(img_blanche);
            }
        }

    }
    //securité et retrocompatibilitée meme si le logiciel est pas encore sorti
    if (banque_materiaux.GetMateriau(0) == nullptr) {//au cas ou on a pas de materiel de base
        int id = banque_materiaux.CreerMateriau("Materiau_Defaut");
        DataMateriel* mat_defaut = banque_materiaux.GetMateriau(id);
        if (mat_defaut) {
            mat_defaut->identifiant = 0;
            Image img_blanche = GenImageColor(1, 1, WHITE);
            mat_defaut->textureAlbedo = LoadTextureFromImage(img_blanche);
            UnloadImage(img_blanche);
        }
    }

    std::vector<std::unique_ptr<SceneNode>> nouvelle_scene;
    nouvelle_scene.reserve(static_cast<size_t>(projet_json["noeuds"].size()));

    for (auto& element_json : projet_json["noeuds"]) {
        if (!element_json.is_object()) {
            continue;
        }

        if (!element_json.contains("type") || !element_json["type"].is_string()) {
            continue;
        }

        std::string type_noeud = element_json["type"].get<std::string>();

        std::unique_ptr<SceneNode> nouveau_noeud = nullptr;
        if(type_noeud == "CubeNode"){
            auto cube = std::make_unique<CubeNode>();
            nouveau_noeud = std::move(cube);
            //ça sert à rien de cast vu qu'il a rien de special le cube
        }
        else if(type_noeud == "SphereNode"){
            auto sphere = std::make_unique<SphereNode>();
            if (element_json.contains("rayon")) sphere->rayon = element_json["rayon"];
            if (element_json.contains("slices")) sphere->slices = element_json["slices"];
            if (element_json.contains("ring")) sphere->ring = element_json["ring"];
            sphere->ReconstruireMesh();
            nouveau_noeud = std::move(sphere);
        }
        else if(type_noeud == "PlaneNode"){
            auto plan = std::make_unique<PlaneNode>();
            if (element_json.contains("width")) plan->width = element_json["width"];
            if (element_json.contains("length")) plan->length = element_json["length"];
            if (element_json.contains("resX")) plan->resX = element_json["resX"];
            if (element_json.contains("resZ")) plan->resZ = element_json["resZ"];
            plan->ReconstruireMesh();
            nouveau_noeud = std::move(plan);
        }
        else if(type_noeud == "CylinderNode"){
            auto cyl = std::make_unique<CylinderNode>();
            if (element_json.contains("radius")) cyl->radius = element_json["radius"];
            if (element_json.contains("height")) cyl->height = element_json["height"];
            if (element_json.contains("slices")) cyl->slices = element_json["slices"];
            cyl->ReconstruireMesh();
            nouveau_noeud = std::move(cyl);
        }
        else if(type_noeud == "ConeNode"){
            auto cone = std::make_unique<ConeNode>();
            if (element_json.contains("radius")) cone->radius = element_json["radius"];
            if (element_json.contains("height")) cone->height = element_json["height"];
            if (element_json.contains("slices")) cone->slices = element_json["slices"];
            cone->ReconstruireMesh();
            nouveau_noeud = std::move(cone);
        }
        else if(type_noeud == "camera3D"){
            if (!element_json.contains("target") || !element_json["target"].is_array() ||
                !element_json.contains("fovy") || !element_json.contains("mode_camera") ||
                !element_json.contains("projetction_cam")) {
                continue;
            }

            auto cam = std::make_unique<CameraNode>();//vu que c'est une camera faut aussi stoquer les info de la camera
            cam->target.x = element_json["target"][0];
            cam->target.y = element_json["target"][1];
            cam->target.z = element_json["target"][2];

            cam->fovy = element_json["fovy"];
            cam->mode_camera = element_json["mode_camera"];
            cam->projetction_cam = element_json["projetction_cam"];
            nouveau_noeud = std::move(cam);//faut le mettre dans le pointeur generique
        }
        else if(type_noeud == "camera2D"){//pareil c'est une camera donc on stoque
            if (!element_json.contains("zoom_camera")) {
                continue;
            }

            auto cam = std::make_unique<Camera2DNode>();
            cam->zoom_camera = element_json["zoom_camera"];
            nouveau_noeud = std::move(cam);
        }
        else if (type_noeud == "SoleilNode") {
            auto sol = std::make_unique<SoleilNode>();
            if (element_json.contains("couleur_lumiere")) {
                sol->couleur_lumiere = { element_json["couleur_lumiere"][0], element_json["couleur_lumiere"][1], element_json["couleur_lumiere"][2] };
            }
            if (element_json.contains("puissance_lumiere")) sol->puissance = element_json["puissance_lumiere"];
            if (element_json.contains("est_allume")) sol->est_allume = element_json["est_allume"];
            if (element_json.contains("ombre_active")) sol->Ombre = element_json["ombre_active"];
            if (element_json.contains("res_shadowmap")) {
                int res = element_json["res_shadowmap"];
                if (res != sol->res_shadowmap) {
                    sol->res_shadowmap = res;
                    sol->changement_shadowmap(); //maj de la RenderTexture2D a la taille
                }
            }
            if (element_json.contains("near_ombre")) sol->near_ombre = element_json["near_ombre"];
            if (element_json.contains("far_ombre")) sol->far_ombre = element_json["far_ombre"];
            nouveau_noeud = std::move(sol);
        }
        else if (type_noeud == "SpotNode") {
            auto spot = std::make_unique<SpotNode>();
            if (element_json.contains("couleur_lumiere")) {
                spot->couleur_lumiere = { element_json["couleur_lumiere"][0], element_json["couleur_lumiere"][1], element_json["couleur_lumiere"][2] };
            }
            if (element_json.contains("puissance_lumiere")) spot->puissance = element_json["puissance_lumiere"];
            if (element_json.contains("est_allume")) spot->est_allume = element_json["est_allume"];
            if (element_json.contains("ombre_active")) spot->Ombre = element_json["ombre_active"];
            if (element_json.contains("res_shadowmap")) {
                int res = element_json["res_shadowmap"];
                if (res != spot->res_shadowmap) {
                    spot->res_shadowmap = res;
                    spot->changement_shadowmap(); //maj de la RenderTexture2D a la taille
                }
            }
            if (element_json.contains("near_ombre")) spot->near_ombre = element_json["near_ombre"];
            if (element_json.contains("far_ombre")) spot->far_ombre = element_json["far_ombre"];
            if (element_json.contains("porte")) spot->porte = element_json["porte"];
            if (element_json.contains("angle")) spot->angle = element_json["angle"];
            if (element_json.contains("angle_interieur")) spot->angle_interieur = element_json["angle_interieur"];
            nouveau_noeud = std::move(spot);
        }
        else if (type_noeud == "AreaLightNode") {
            auto area = std::make_unique<AreaLightNode>();
            if (element_json.contains("couleur_lumiere")) {
                area->couleur_lumiere = { element_json["couleur_lumiere"][0], element_json["couleur_lumiere"][1], element_json["couleur_lumiere"][2] };
            }
            if (element_json.contains("puissance_lumiere")) area->puissance = element_json["puissance_lumiere"];
            if (element_json.contains("est_allume")) area->est_allume = element_json["est_allume"];
            if (element_json.contains("porte")) area->porte = element_json["porte"];           
            nouveau_noeud = std::move(area);
        }
        else if (type_noeud == "LightNode") {
            auto lum = std::make_unique<LightNode>();
            if (element_json.contains("puissance_lumiere")) lum->puissance = element_json["puissance_lumiere"];
            if (element_json.contains("intensite_lumiere")) lum->intensite = element_json["intensite_lumiere"];
            if (element_json.contains("est_allume")) lum->est_allume = element_json["est_allume"];
            if (element_json.contains("couleur_lumiere")) {
                lum->couleur_lumiere = { element_json["couleur_lumiere"][0], element_json["couleur_lumiere"][1], element_json["couleur_lumiere"][2] };
            }
            nouveau_noeud = std::move(lum);
        }else if(type_noeud == "ModeleNode"){
            auto mod = std::make_unique<ModeleNode>();
            if(element_json.contains("chemin_modele")){
                mod->chemin_modele = element_json["chemin_modele"];
                mod->ChargerFichier3D(mod->chemin_modele, &banque_modeles);
            }
            nouveau_noeud = std::move(mod);
            //je connais pas les autre propriétées specifiques au modele a charger et sauvgarder
        }
        else{//par défaut si c'est rien on skip le noeud
            continue;
        }

        if (nouveau_noeud == nullptr) {//faut remplir le noeud avec les info lue de base DRY
            continue;
        }

        if (!element_json.contains("nom") ||
            !element_json.contains("couleur") || !element_json.contains("position") ||
            !element_json.contains("rotation") || !element_json.contains("taille")) {
            continue;
        }

        nouveau_noeud->type = type_noeud;
        nouveau_noeud->nom = element_json["nom"];
        nouveau_noeud->isSelected = element_json.value("isSelected", false);
        //pour la couleur faut voir comment je fait passer ça on va dire un tableau de 4 float
        nouveau_noeud->couleur.r = element_json["couleur"][0];
        nouveau_noeud->couleur.g = element_json["couleur"][1];
        nouveau_noeud->couleur.b = element_json["couleur"][2];
        nouveau_noeud->couleur.a = element_json["couleur"][3];
        //pour la position c'est un vecteur pareil
        nouveau_noeud->position.x = element_json["position"][0];
        nouveau_noeud->position.y = element_json["position"][1];
        nouveau_noeud->position.z = element_json["position"][2];
        //rotation
        nouveau_noeud->rotation.x = element_json["rotation"][0];
        nouveau_noeud->rotation.y = element_json["rotation"][1];
        nouveau_noeud->rotation.z = element_json["rotation"][2];
        if (element_json.contains("orientation")) {
            nouveau_noeud->orientation = {
                element_json["orientation"][0],
                element_json["orientation"][1],
                element_json["orientation"][2],
                element_json["orientation"][3]
            };
        } else {
            //rétrocompatibilité si fichier contient que "rotation"
            nouveau_noeud->orientation = QuaternionFromEuler(
                nouveau_noeud->rotation.x * DEG2RAD,
                nouveau_noeud->rotation.y * DEG2RAD,
                nouveau_noeud->rotation.z * DEG2RAD
            );
        }
        nouveau_noeud->taille.x = element_json["taille"][0];
        nouveau_noeud->taille.y = element_json["taille"][1];
        nouveau_noeud->taille.z = element_json["taille"][2];
        nouveau_noeud->emetOmbre   = element_json.value("emetOmbre", true); //true pour retrocompatibilité
        nouveau_noeud->recoitOmbre = element_json.value("recoitOmbre", true);
        if (element_json.contains("id_materiau")) {
            nouveau_noeud->id_materiau = element_json["id_materiau"];
        } else {
            nouveau_noeud->id_materiau = 0; //le matériau par défaut
        }
        nouvelle_scene.push_back(std::move(nouveau_noeud));//move pour déplacer la propriété du pointeur
    }
    
    Deselectionne();
    sceneNodes = std::move(nouvelle_scene);
    //pour reselectioner les objets
    for (auto& noeud : sceneNodes) {
        if (noeud->isSelected) {
            noeudSelectionne.push_back(noeud.get());
        }
    }
}


