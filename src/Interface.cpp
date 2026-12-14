#include "Interface.h"

//pour les log
EditorContext* contexte_global_pour_les_logs = nullptr;
int * nb_lignes_max_console; //pointeur argument

//apparence choisie dans Paramètres > Apparence (enregistrée dans apparence.txt)
bool theme_clair = false;
ImVec4 couleur_accent = {0.32f, 0.52f, 0.65f, 1.0f};
const char* FICHIER_APPARENCE = "apparence.txt";

//couleur de selection (recalculée a partir de couleur_accent)
ImVec4 ACCENT       = {0.32f, 0.52f, 0.65f, 1.0f};
ImVec4 ACCENT_CLAIR = {0.38f, 0.60f, 0.75f, 1.0f};

//la meme couleur avec une autre transparence
ImVec4 Avec_Alpha(ImVec4 couleur, float alpha){
    return {couleur.x, couleur.y, couleur.z, alpha};
}

//un peu plus clair
ImVec4 Eclaircir(ImVec4 couleur){
    return {std::min(couleur.x + 0.08f, 1.0f), std::min(couleur.y + 0.08f, 1.0f), std::min(couleur.z + 0.08f, 1.0f), couleur.w};
}

//les couleurs et les tailles de l'interface
void Appliquer_Theme(){
    ACCENT = couleur_accent;
    ACCENT_CLAIR = Eclaircir(couleur_accent);

    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding    = 0.0f;
    s.ChildRounding     = 2.0f;
    s.FrameRounding     = 3.0f;
    s.PopupRounding     = 3.0f;
    s.TabRounding       = 3.0f;
    s.GrabRounding      = 3.0f;
    s.ScrollbarRounding = 3.0f;
    s.WindowBorderSize  = 1.0f;
    s.FrameBorderSize   = 0.0f;
    s.WindowPadding     = {8, 8};
    s.FramePadding      = {6, 4};
    s.ItemSpacing       = {6, 5};
    s.IndentSpacing     = 14.0f;
    s.ScrollbarSize     = 12.0f;
    s.WindowTitleAlign  = {0.0f, 0.5f};

    ImVec4* c = s.Colors;
    if (theme_clair){
        //theme clair
        c[ImGuiCol_Text]                 = {0.10f, 0.10f, 0.10f, 1};
        c[ImGuiCol_TextDisabled]         = {0.45f, 0.45f, 0.45f, 1};
        c[ImGuiCol_WindowBg]             = {0.86f, 0.86f, 0.86f, 1};
        c[ImGuiCol_ChildBg]              = {0.82f, 0.82f, 0.82f, 1};
        c[ImGuiCol_PopupBg]              = {0.92f, 0.92f, 0.92f, 0.98f};
        c[ImGuiCol_Border]               = {0.68f, 0.68f, 0.68f, 1};
        c[ImGuiCol_FrameBg]              = {0.97f, 0.97f, 0.97f, 1};
        c[ImGuiCol_FrameBgHovered]       = {0.93f, 0.93f, 0.93f, 1};
        c[ImGuiCol_FrameBgActive]        = {0.90f, 0.90f, 0.90f, 1};
        c[ImGuiCol_TitleBg]              = {0.78f, 0.78f, 0.78f, 1};
        c[ImGuiCol_TitleBgActive]        = {0.78f, 0.78f, 0.78f, 1};
        c[ImGuiCol_MenuBarBg]            = {0.78f, 0.78f, 0.78f, 1};
        c[ImGuiCol_ScrollbarBg]          = {0.82f, 0.82f, 0.82f, 1};
        c[ImGuiCol_ScrollbarGrab]        = {0.62f, 0.62f, 0.62f, 1};
        c[ImGuiCol_Button]               = {0.74f, 0.74f, 0.74f, 1};
        c[ImGuiCol_ButtonHovered]        = {0.68f, 0.68f, 0.68f, 1};
        c[ImGuiCol_HeaderHovered]        = {0.74f, 0.74f, 0.74f, 1};
        c[ImGuiCol_Separator]            = {0.70f, 0.70f, 0.70f, 1};
        c[ImGuiCol_Tab]                  = {0.80f, 0.80f, 0.80f, 1};
        c[ImGuiCol_TabHovered]           = {0.70f, 0.70f, 0.70f, 1};
        c[ImGuiCol_TabActive]            = {0.88f, 0.88f, 0.88f, 1};
        c[ImGuiCol_TabUnfocused]         = {0.80f, 0.80f, 0.80f, 1};
        c[ImGuiCol_TabUnfocusedActive]   = {0.85f, 0.85f, 0.85f, 1};
    }else{
        //theme sombre
        c[ImGuiCol_Text]                 = {0.86f, 0.86f, 0.86f, 1};
        c[ImGuiCol_TextDisabled]         = {0.55f, 0.55f, 0.55f, 1};
        c[ImGuiCol_WindowBg]             = {0.27f, 0.27f, 0.27f, 1};
        c[ImGuiCol_ChildBg]              = {0.22f, 0.22f, 0.22f, 1};
        c[ImGuiCol_PopupBg]              = {0.20f, 0.20f, 0.20f, 0.98f};
        c[ImGuiCol_Border]               = {0.16f, 0.16f, 0.16f, 1};
        c[ImGuiCol_FrameBg]              = {0.17f, 0.17f, 0.17f, 1};
        c[ImGuiCol_FrameBgHovered]       = {0.21f, 0.21f, 0.21f, 1};
        c[ImGuiCol_FrameBgActive]        = {0.24f, 0.24f, 0.24f, 1};
        c[ImGuiCol_TitleBg]              = {0.21f, 0.21f, 0.21f, 1};
        c[ImGuiCol_TitleBgActive]        = {0.21f, 0.21f, 0.21f, 1};
        c[ImGuiCol_MenuBarBg]            = {0.21f, 0.21f, 0.21f, 1};
        c[ImGuiCol_ScrollbarBg]          = {0.20f, 0.20f, 0.20f, 1};
        c[ImGuiCol_ScrollbarGrab]        = {0.38f, 0.38f, 0.38f, 1};
        c[ImGuiCol_Button]               = {0.36f, 0.36f, 0.36f, 1};
        c[ImGuiCol_ButtonHovered]        = {0.44f, 0.44f, 0.44f, 1};
        c[ImGuiCol_HeaderHovered]        = {0.40f, 0.40f, 0.40f, 1};
        c[ImGuiCol_Separator]            = {0.18f, 0.18f, 0.18f, 1};
        c[ImGuiCol_Tab]                  = {0.22f, 0.22f, 0.22f, 1};
        c[ImGuiCol_TabHovered]           = {0.40f, 0.40f, 0.40f, 1};
        c[ImGuiCol_TabActive]            = {0.33f, 0.33f, 0.33f, 1};
        c[ImGuiCol_TabUnfocused]         = {0.22f, 0.22f, 0.22f, 1};
        c[ImGuiCol_TabUnfocusedActive]   = {0.30f, 0.30f, 0.30f, 1};
    }

    //la couleur d'accent, pareil pour les 2 themes
    c[ImGuiCol_CheckMark]            = ACCENT_CLAIR;
    c[ImGuiCol_SliderGrab]           = ACCENT;
    c[ImGuiCol_SliderGrabActive]     = ACCENT_CLAIR;
    c[ImGuiCol_ButtonActive]         = ACCENT;
    c[ImGuiCol_Header]               = ACCENT;
    c[ImGuiCol_HeaderActive]         = ACCENT_CLAIR;
    c[ImGuiCol_TextSelectedBg]       = Avec_Alpha(ACCENT, 0.5f);
}

//format : theme_clair (0 ou 1) puis rouge vert bleu
void Sauvegarder_Apparence(){
    std::ofstream fichier(FICHIER_APPARENCE);
    if (fichier.is_open()){
        fichier << theme_clair << " " << couleur_accent.x << " " << couleur_accent.y << " " << couleur_accent.z;
    }
}

//si le fichier existe pas on garde les valeurs de base
void Charger_Apparence(){
    std::ifstream fichier(FICHIER_APPARENCE);
    if (fichier.is_open()){
        fichier >> theme_clair >> couleur_accent.x >> couleur_accent.y >> couleur_accent.z;
    }
}

//sous menu de Paramètres : theme et couleur d'accent
void Dessiner_Menu_Apparence(){
    if (ImGui::BeginMenu("Apparence")){
        bool changement = false;

        if (ImGui::MenuItem("Sombre", nullptr, !theme_clair)){
            theme_clair = false;
            changement = true;
        }
        if (ImGui::MenuItem("Clair", nullptr, theme_clair)){
            theme_clair = true;
            changement = true;
        }
        ImGui::Separator();

        ImGui::TextDisabled("Couleur d'accent");
        const char* noms_couleurs[6] = { "Bleu", "Violet", "Corail", "Menthe", "Rose", "Orange" };
        ImVec4 couleurs[6] = {
            {0.32f, 0.52f, 0.65f, 1.0f},
            {0.55f, 0.42f, 0.85f, 1.0f},
            {0.90f, 0.45f, 0.35f, 1.0f},
            {0.25f, 0.70f, 0.52f, 1.0f},
            {0.85f, 0.38f, 0.58f, 1.0f},
            {0.90f, 0.60f, 0.22f, 1.0f}
        };
        for (int i = 0; i < 6; i++){
            if (i > 0) ImGui::SameLine();
            if (ImGui::ColorButton(noms_couleurs[i], couleurs[i], ImGuiColorEditFlags_NoTooltip, {22, 22})){
                couleur_accent = couleurs[i];
                changement = true;
            }
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", noms_couleurs[i]);
        }

        if (ImGui::ColorEdit3("Personnalisée", &couleur_accent.x, ImGuiColorEditFlags_NoInputs)){
            changement = true;
        }

        if (changement){
            Appliquer_Theme();
            Sauvegarder_Apparence();
        }
        ImGui::EndMenu();
    }
}

//l'outil du gizmo (Z deplacer, E tourner, R echelle)
ImGuizmo::OPERATION operation_gizmo = ImGuizmo::TRANSLATE;
ImGuizmo::MODE mode_gizmo = ImGuizmo::LOCAL;

//hauteur de la barre d'outils sous le menu
const float HAUTEUR_BARRE = 34.0f;

//bouton qui reste bleu quand il est actif + bulle aide
bool Bouton_Outil(const char* label, bool actif, const char* aide){
    if (actif) ImGui::PushStyleColor(ImGuiCol_Button, ACCENT);
    bool clic = ImGui::Button(label);
    if (actif) ImGui::PopStyleColor();
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", aide);
    ImGui::SameLine();
    return clic;
}

//la barre fixe sous le menu avec les outils du gizmo
void Dessiner_BarreOutils(){
    ImGui::SetNextWindowPos({0, ImGui::GetFrameHeight()});
    ImGui::SetNextWindowSize({(float)GetScreenWidth(), HAUTEUR_BARRE});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {8, 4});
    ImGui::Begin("BarreOutils", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse);
    ImGui::PopStyleVar();

    if (Bouton_Outil("Déplacer", operation_gizmo == ImGuizmo::TRANSLATE, "Déplacer (Z)")) operation_gizmo = ImGuizmo::TRANSLATE;
    if (Bouton_Outil("Tourner",  operation_gizmo == ImGuizmo::ROTATE,    "Tourner (E)"))  operation_gizmo = ImGuizmo::ROTATE;
    if (Bouton_Outil("Échelle",  operation_gizmo == ImGuizmo::SCALE,     "Échelle (R)"))  operation_gizmo = ImGuizmo::SCALE;
    //les 3 gizmo en meme temps
    if (Bouton_Outil("Universel", operation_gizmo == ImGuizmo::UNIVERSAL, "Déplacer, tourner et échelle en même temps")) operation_gizmo = ImGuizmo::UNIVERSAL;
    ImGui::TextDisabled("|");
    ImGui::SameLine();
    if (Bouton_Outil("Local", mode_gizmo == ImGuizmo::LOCAL, "Axes de l'objet")) mode_gizmo = ImGuizmo::LOCAL;
    if (Bouton_Outil("Monde", mode_gizmo == ImGuizmo::WORLD, "Axes du monde"))   mode_gizmo = ImGuizmo::WORLD;

    ImGui::End();
}

//pour le clic droit, le menu Édition et les raccourcis
void Dupliquer_Selection(SceneManager& La_scene, EditorContext& Les_variables){
    for (auto & element : La_scene.GetSelection()){
        //faut dupliquer tout les elements selectionnées
        La_scene.AjouterNoeud(element->Cloner());
    }
    Les_variables.flag_changements = true;
}

void Supprimer_Selection(SceneManager& La_scene, EditorContext& Les_variables){
    std::vector<SceneNode*> selection = La_scene.GetSelection(); //copie car on supprime pendant la boucle
    for (auto & element : selection){
        La_scene.SupprimerNoeud(element);
    }
    La_scene.Deselectionne();
    Les_variables.flag_changements = true;
}

//raccourcis clavier
void Gerer_Raccourcis(SceneManager& La_scene, EditorContext& Les_variables){
    if (Les_variables.modeFlyActif) return;    //en vol le clavier sert a bouger
    if (ImGui::GetIO().WantTextInput) return;  //si on ecrit dans un champ on ignore

    bool a_selection = !La_scene.GetSelection().empty();
    if (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)){
        if (IsKeyPressed(KEY_D) && a_selection) Dupliquer_Selection(La_scene, Les_variables);
        return; //avec ctrl on change pas d'outil
    }
    if (IsKeyPressed(KEY_DELETE) && a_selection) Supprimer_Selection(La_scene, Les_variables);
    //sur azerty c'est Z E R
    if (IsKeyPressed(KEY_W)) operation_gizmo = ImGuizmo::TRANSLATE;
    if (IsKeyPressed(KEY_E)) operation_gizmo = ImGuizmo::ROTATE;
    if (IsKeyPressed(KEY_R)) operation_gizmo = ImGuizmo::SCALE;
}

//pour ranger les fenetres
bool ranger_fenetres = true; //true au lancement pour tout ranger direct

//les fenetres qu'on peut afficher ou cacher dans le menu Fenêtres
//au lancement seulement outliner et inspecteur, le reste s'ouvre avec le menu
bool afficher_ajouts          = true;
bool afficher_outliner        = true;
bool afficher_inspecteur      = true;
bool afficher_controle_camera = false;
bool afficher_type_camera     = false;
bool afficher_code            = false;
bool afficher_console         = false;

//place chaque fenetre selon la taille de l'ecran
void Ranger_Fenetres(){
    float W = (float)GetScreenWidth();
    float H = (float)GetScreenHeight();
    float menu = ImGui::GetFrameHeight(); //hauteur de la barre de menu
    float hauteur_ajouts = 80.0f;         //la barre des boutons d'ajout en haut
    float haut = menu + HAUTEUR_BARRE + hauteur_ajouts; //la ou commencent les colonnes
    float reste = H - haut;               //la hauteur qui reste en dessous

    float gauche = W * 0.18f;             //largeur colonne gauche
    float droite = W * 0.25f;             //largeur colonne droite
    float milieu = W - gauche - droite;   //le centre reste libre pour la 3D
    float bas = H * 0.25f;                //hauteur console / code

    //en haut sur toute la largeur
    ImGui::SetWindowPos ("Ajouts", {0, menu + HAUTEUR_BARRE});
    ImGui::SetWindowSize("Ajouts", {W, hauteur_ajouts});

    //colonne de gauche : les fenetres caméra en bas, l'outliner prend tout le reste
    float hauteur_controle = 0.0f;
    float hauteur_type = 0.0f;
    if (afficher_controle_camera) {
        hauteur_controle = reste * 0.3f;
    }
    if (afficher_type_camera) {
        hauteur_type = reste * 0.2f;
    }
    float hauteur_outliner = reste - hauteur_controle - hauteur_type;
    ImGui::SetWindowPos ("Outliner", {0, haut});
    ImGui::SetWindowSize("Outliner", {gauche, hauteur_outliner});
    ImGui::SetWindowPos ("Contrôle Caméra", {0, haut + hauteur_outliner});
    ImGui::SetWindowSize("Contrôle Caméra", {gauche, hauteur_controle});
    ImGui::SetWindowPos ("Type de caméra", {0, haut + hauteur_outliner + hauteur_controle});
    ImGui::SetWindowSize("Type de caméra", {gauche, hauteur_type});

    //colonne de droite (inspecteur + shader en onglets)
    ImGui::SetWindowPos ("Inspecteur", {W - droite, haut});
    ImGui::SetWindowSize("Inspecteur", {droite, reste});

    //en bas au milieu cote a cote
    ImGui::SetWindowPos ("Console", {gauche, H - bas});
    ImGui::SetWindowSize("Console", {milieu * 0.5f, bas});
    ImGui::SetWindowPos ("Appercu code", {gauche + milieu * 0.5f, H - bas});
    ImGui::SetWindowSize("Appercu code", {milieu * 0.5f, bas});
}

//les boutons d'ajout rangés par onglets
void Dessiner_Boutons_Ajouts(SceneManager& La_scene, EditorContext& Les_variables){
    if (!afficher_ajouts) return;
    ImGui::Begin("Ajouts", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
    ImVec2 taille_bouton = {78.0f, 28.0f};
    if (ImGui::BeginTabBar("OngletsAjouts")){
        if (ImGui::BeginTabItem("Objets")){
            if(ImGui::Button("Cube", taille_bouton)){
                La_scene.AjouterCube();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Modele", taille_bouton)){
                La_scene.AjouterModele();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Sphere", taille_bouton)){
                La_scene.AjouterSphere();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Cone", taille_bouton)){
                La_scene.AjouterCone();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Cylindre", taille_bouton)){
                La_scene.AjouterCylindre();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Plane", taille_bouton)){
                La_scene.AjouterPlan();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Lumières")){
            if(ImGui::Button("Light", taille_bouton)){
                La_scene.AjouterLight();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Soleil", taille_bouton)){
                La_scene.AjouterSoleil();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Spot", taille_bouton)){
                La_scene.AjouterSpot();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Area", taille_bouton)){
                La_scene.AjouterArea();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Caméras")){
            if(ImGui::Button("Camera3D", taille_bouton)){
                La_scene.AjouterCamera3D();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::SameLine();
            if(ImGui::Button("Camera2D", taille_bouton)){
                La_scene.AjouterCamera2D();
                Les_variables.flag_changements = true; //pour mettre à jour le code
            }
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}

void Systeme_fichier(){
    if (ImGui::MenuItem("Exporter")) {
        IGFD::FileDialogConfig config;
        config.path = ".";
        config.fileName = "exporte.cpp";
        config.flags = ImGuiFileDialogFlags_ConfirmOverwrite;
        ImGuiFileDialog::Instance()->OpenDialog(
            "DlgExport", // cle unique
            "Choisir un nom de fichier",
            ".cpp",
            config
        );
    }
    if (ImGui::MenuItem("Enregistrer")) {
        IGFD::FileDialogConfig config;
        config.path = ".";
        config.fileName = "sauvegarde.json";
        config.flags = ImGuiFileDialogFlags_ConfirmOverwrite;
        ImGuiFileDialog::Instance()->OpenDialog(
            "DlgSauvegarde",
            "Choisir un nom de projet",
            ".json",
            config
        );
    }
    if (ImGui::MenuItem("Ouvrir...")) {
        IGFD::FileDialogConfig config;
        config.path = ".";
        config.countSelectionMax = 1;
        config.flags = ImGuiFileDialogFlags_Modal;
        ImGuiFileDialog::Instance()->OpenDialog("DlgOuvrir", "Ouvrir un projet", ".json", config);
    }
}


void Dessin_Dialogue_fichier(SceneManager& La_scene, EditorContext& Les_variables){
    ImVec2 taille(800, 500);

    //bouton export
    if (ImGuiFileDialog::Instance()->Display("DlgExport", ImGuiWindowFlags_NoCollapse, taille)) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            std::string contenu = GenererCodeComplet(
                La_scene.GetNodes(), &La_scene.banque_materiaux,
                &La_scene.shaderManager, &La_scene.banque_modeles, Les_variables);
            Exporter(ImGuiFileDialog::Instance()->GetFilePathName(), contenu);
        }
        ImGuiFileDialog::Instance()->Close();
    }

    //bouton sauvegarde
    if (ImGuiFileDialog::Instance()->Display("DlgSauvegarde", ImGuiWindowFlags_NoCollapse, taille)) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            La_scene.SauvegarderProjet(ImGuiFileDialog::Instance()->GetFilePathName());
        }
        ImGuiFileDialog::Instance()->Close();
    }

    //bouton ouvrir
    if (ImGuiFileDialog::Instance()->Display("DlgOuvrir", ImGuiWindowFlags_NoCollapse, taille)) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            La_scene.ChargerProjet(ImGuiFileDialog::Instance()->GetFilePathName());
        }
        ImGuiFileDialog::Instance()->Close();
    }
}


void Dessiner_MenuPrincipale(SceneManager& La_scene, EditorContext& Les_variables, Parametres& Les_parametres){
    //recuperation des variables etc
    std::vector<SceneNode*> noeuds_selectione = La_scene.GetSelection();
    //pour le menu de modification quand on selectionne un objets
    if(!noeuds_selectione.empty()){
        if(ImGui::BeginPopupContextVoid("MenuActions", ImGuiPopupFlags_MouseButtonRight)){

            if(ImGui::MenuItem("Supprimer", "Suppr")){
                Supprimer_Selection(La_scene, Les_variables);
            }
            if(ImGui::MenuItem("Dupliquer", "Ctrl+D")){
                Dupliquer_Selection(La_scene, Les_variables);
            }

            ImGui::EndPopup();
        }
    }
    //la barre d'en haut
    if(ImGui::BeginMainMenuBar()){
        //le nom du logiciel en couleur d'accent
        ImGui::TextColored(ACCENT, "Rlender");

        if(ImGui::BeginMenu("Fichier")){
            //si c'est true c'est qu'on a cliqué dessus
            Systeme_fichier();
            ImGui::EndMenu();
        }
        //grisé si rien de selectionné
        if (ImGui::BeginMenu("Édition")) {
            bool a_selection = !noeuds_selectione.empty();
            if (ImGui::MenuItem("Dupliquer", "Ctrl+D", false, a_selection)) Dupliquer_Selection(La_scene, Les_variables);
            if (ImGui::MenuItem("Supprimer", "Suppr",  false, a_selection)) Supprimer_Selection(La_scene, Les_variables);
            ImGui::Separator();
            if (ImGui::MenuItem("Tout désélectionner", nullptr, false, a_selection)) La_scene.Deselectionne();
            ImGui::EndMenu();
        }
        //les memes que dans la fenetre Ajouts
        if (ImGui::BeginMenu("Créer")) {
            if (ImGui::MenuItem("Cube"))      { La_scene.AjouterCube();     Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Sphère"))    { La_scene.AjouterSphere();   Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Cône"))      { La_scene.AjouterCone();     Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Cylindre"))  { La_scene.AjouterCylindre(); Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Plan"))      { La_scene.AjouterPlan();     Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Modèle"))    { La_scene.AjouterModele();   Les_variables.flag_changements = true; }
            ImGui::Separator();
            if (ImGui::MenuItem("Lumière"))   { La_scene.AjouterLight();    Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Soleil"))    { La_scene.AjouterSoleil();   Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Spot"))      { La_scene.AjouterSpot();     Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Area"))      { La_scene.AjouterArea();     Les_variables.flag_changements = true; }
            ImGui::Separator();
            if (ImGui::MenuItem("Caméra 3D")) { La_scene.AjouterCamera3D(); Les_variables.flag_changements = true; }
            if (ImGui::MenuItem("Caméra 2D")) { La_scene.AjouterCamera2D(); Les_variables.flag_changements = true; }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Paramètres")) {
            Dessiner_Menu_Apparence();
            ImGui::Separator();
            bool Changement = false;//c'est remis à false à chaque fois

            if (ImGui::SliderInt("Seuil de Sauvegarde", &Les_parametres.limiteSauvgarde, 10, 200)) {
                Changement = true;
            }

            if (ImGui::InputInt("Largeur", &Les_parametres.screenWidth)) {
                Changement = true;
            }

            //si utilisateur tape un nouveau chiffre pour la hauteur
            if (ImGui::InputInt("Hauteur", &Les_parametres.screenHeight)) {
                Changement = true;
            }
            //pour changer le nombre de lignes max de la console
            if (ImGui::InputInt("lignes log", &Les_parametres.nb_lignes_max_console)) {
                Changement = true;
            }
            if(ImGui::Button("Plein ecran")){
                //on met le mode plein ecrant ou on le desactive
                if (!IsWindowState(FLAG_WINDOW_MAXIMIZED)){
                    Les_parametres.Plein_ecran = 1;
                    //int taille_ecrant = GetCurrentMonitor();
                    //SetWindowSize(GetMonitorWidth(taille_ecrant),GetMonitorHeight(taille_ecrant));
                    //ToggleFullscreen
                    MaximizeWindow();
                    Changement = true;
                }else{
                    Les_parametres.Plein_ecran = 0;
                    SetWindowSize(Les_parametres.screenWidth,Les_parametres.screenHeight);
                    RestoreWindow();
                    //ToggleFullscreen();
                    Changement = true;
                }
                //std::cout << "largeur : " << GetMonitorWidth(GetCurrentMonitor()) << " hauteur : " << GetMonitorHeight(GetCurrentMonitor()) << std::endl;
            }

            if(Changement){
                //enregistre que quand la valeur change
                SauvegarderConfig(Les_parametres);
                //pour appliquer les changements
                //ChargerConfig(Les_parametres);
                SetWindowSize(Les_parametres.screenWidth, Les_parametres.screenHeight);
            }
            ImGui::EndMenu();

        }
        //pour remettre les fenetres a leur place si on les a bougées
        if (ImGui::BeginMenu("Fenêtres")) {
            //coché = la fenetre est affichée
            ImGui::MenuItem("Ajouts",          nullptr, &afficher_ajouts);
            ImGui::MenuItem("Outliner",        nullptr, &afficher_outliner);
            ImGui::MenuItem("Inspecteur",      nullptr, &afficher_inspecteur);
            ImGui::MenuItem("Contrôle Caméra", nullptr, &afficher_controle_camera);
            ImGui::MenuItem("Type de caméra",  nullptr, &afficher_type_camera);
            ImGui::MenuItem("Aperçu du code",  nullptr, &afficher_code);
            ImGui::MenuItem("Console",         nullptr, &afficher_console);
            ImGui::Separator();
            if (ImGui::MenuItem("Ranger les fenêtres")) {
                ranger_fenetres = true;
            }
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
    Dessin_Dialogue_fichier(La_scene, Les_variables);
}

//une couleur et un nom pour chaque type d'objet
ImU32 Couleur_Type(const std::string& type){
    if (type == "Camera3D")   return IM_COL32(120, 200, 140, 255); //vert
    if (type == "Camera2D")   return IM_COL32(120, 200, 140, 255); //vert
    if (type == "LightNode")  return IM_COL32(240, 200,  90, 255); //jaune
    if (type == "SpotNode")   return IM_COL32(240, 200,  90, 255); //jaune
    if (type == "AreaLightNode") return IM_COL32(240, 200,  90, 255); //jaune
    if (type == "SoleilNode") return IM_COL32(250, 150,  70, 255); //orange
    if (type == "ModeleNode") return IM_COL32(180, 140, 230, 255); //violet
    return IM_COL32(110, 170, 210, 255);                           //bleu pour le reste (cube...)
}

const char* Nom_Type(const std::string& type){
    if (type == "Camera3D")   return "Caméra";
    if (type == "Camera2D")   return "Caméra";
    if (type == "LightNode")  return "Lumière";
    if (type == "SpotNode")   return "Lumière";
    if (type == "AreaLightNode") return "Lumière";
    if (type == "SoleilNode") return "Soleil";
    if (type == "ModeleNode") return "Modèle";
    return "Mesh";
}

void Dessiner_Hierarchie(SceneManager& La_scene, EditorContext& Les_variables){
    if (!afficher_outliner) return;
    ImGui::Begin("Outliner", &afficher_outliner);
        //recherche par nom
        static ImGuiTextFilter filtre;
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputTextWithHint("##filtre", "Rechercher...", filtre.InputBuf, IM_ARRAYSIZE(filtre.InputBuf))){
            filtre.Build();
        }
        ImGui::Spacing();

        if (La_scene.GetNodes().empty()){
            ImGui::TextDisabled("Scène vide.");
            ImGui::TextDisabled("Ajoute un objet avec Ajouts ou Créer.");
        }

        bool est_selectione = false;
        std::vector<SceneNode*> selection = La_scene.GetSelection();//variable temporaire
        for (size_t i = 0; i < La_scene.GetNodes().size(); i++){
            SceneNode* noeud = La_scene.GetNodes()[i].get();
            if (!filtre.PassFilter(noeud->nom.c_str())) continue; //on saute ceux qui correspondent pas a la recherche

            // un label unique pour chaque objet (les espaces c'est pour laisser la place au rond de couleur)
            std::string label = "      " + noeud->nom + "##" + std::to_string(i);
            auto it = std::find(selection.begin(), selection.end(), noeud);

            est_selectione = (it != selection.end());
            // faut mettre a jour le pointeur selectioneur
            if (ImGui::Selectable(label.c_str(), est_selectione)){
                if(IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)){
                    La_scene.SceneManager::ToggleSelection(noeud);
                }else{
                    // faut désélectionner l'ancien et selectionner le nouveau mais c'est fait par la fonction setseleciton
                    La_scene.SceneManager::SetSelection(noeud);
                    Les_variables.flag_changements = true;
                }
            }

            //le rond de couleur a gauche et le type a droite, dessinés par dessus la ligne
            ImVec2 coin_haut = ImGui::GetItemRectMin();
            ImVec2 coin_bas  = ImGui::GetItemRectMax();
            ImDrawList* dessin = ImGui::GetWindowDrawList();
            std::string type = noeud->GetType();
            dessin->AddCircleFilled({coin_haut.x + 10, (coin_haut.y + coin_bas.y) * 0.5f}, 4.0f, Couleur_Type(type));
            const char* nom_type = Nom_Type(type);
            ImVec2 taille_texte = ImGui::CalcTextSize(nom_type);
            ImVec2 pos = {coin_bas.x - taille_texte.x - 6, coin_haut.y + (coin_bas.y - coin_haut.y - taille_texte.y) * 0.5f};
            ImU32 couleur;
            if(est_selectione){
                couleur = ImGui::GetColorU32(ImGuiCol_Text);
            }else{
                couleur = ImGui::GetColorU32(ImGuiCol_TextDisabled);
            }
            dessin->AddText(pos, couleur, nom_type);
        }
    ImGui::End();
}
void Dessiner_Materiaux_Manager(SceneManager& La_scene, EditorContext& Les_variables, std::vector<SceneNode*> noeuds_selectione){
    ImGui::Text("Materiau");
    SceneNode* objet = noeuds_selectione[0];
    ManagerMateriel* banque = Les_variables.banque_materiaux;
    if (banque != nullptr) {
        //le matériau actuellement assigné à l'objet
        DataMateriel* mat_actuel = banque->GetMateriau(objet->id_materiau);
        std::string nom_mat_actuel = (mat_actuel != nullptr) ? mat_actuel->nom : "Inconnu";

        //liste déroulante pour choisir matériau
        if (ImGui::BeginCombo("Materiau Assigné", nom_mat_actuel.c_str())) {
            for (auto& mat : banque->GetTousLesMateriaux()) {
                bool est_selectione = (objet->id_materiau == mat.identifiant);
                if (ImGui::Selectable(mat.nom.c_str(), est_selectione)) {
                    objet->id_materiau = mat.identifiant;
                    Les_variables.flag_changements = true;
                }
                if (est_selectione) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
            }
            ImGui::Spacing();

            ImGui::InputText("Nom du Materiel", &Les_variables.nom_nouveau_materiau[0], 64);
            if (ImGui::Button("Créer un Matériel")){
                //std::string nom = "Materiau_" + std::to_string(banque->GetTousLesMateriaux().size());
                int nouvel_identifiant = banque->CreerMateriau(Les_variables.nom_nouveau_materiau.c_str());
                objet->id_materiau = nouvel_identifiant;
                //reset le nom
                Les_variables.nom_nouveau_materiau = "Nouveau_Materiau" + std::string(64, '\0');
                Les_variables.flag_changements = true;//pour la sauvgarde
            }
                //pour editer me materiau
                if (mat_actuel != nullptr) {
                    ImGui::Indent(); //décalage l'UI vers la droite
                    if (ImGui::BeginCombo("Shader du Matériau", mat_actuel->nom_shader_actuel.c_str())) {
                        for (auto const& [nom_shader, shader_obj] : La_scene.shaderManager.dictionnaire_shaders) {
                            bool est_selectionne = (mat_actuel->nom_shader_actuel == nom_shader);
                            if (ImGui::Selectable(nom_shader.c_str(), est_selectionne)) {
                                mat_actuel->nom_shader_actuel = nom_shader;
                                Les_variables.flag_changements = true;
                            }
                            if (est_selectionne) {
                                ImGui::SetItemDefaultFocus();
                            }
                        }
                        ImGui::EndCombo();
                    }
                    //ImGui utilise des float (0.0f à 1.0f) pour les couleurs mais Raylib utilise des octets (0 à 255)
                    float couleur_float[4] = {
                        mat_actuel->couleurAlbedo.r / 255.0f,
                        mat_actuel->couleurAlbedo.g / 255.0f,
                        mat_actuel->couleurAlbedo.b / 255.0f,
                        mat_actuel->couleurAlbedo.a / 255.0f
                    };

                    if (ImGui::ColorEdit4("Couleur", couleur_float)) {
                        //si changement couleur dans ImGui maj donnée Raylib
                        mat_actuel->couleurAlbedo.r = (unsigned char)(couleur_float[0] * 255.0f);
                        mat_actuel->couleurAlbedo.g = (unsigned char)(couleur_float[1] * 255.0f);
                        mat_actuel->couleurAlbedo.b = (unsigned char)(couleur_float[2] * 255.0f);
                        mat_actuel->couleurAlbedo.a = (unsigned char)(couleur_float[3] * 255.0f);
                        Les_variables.flag_changements = true;
                    }

                    }
                    if (mat_actuel->identifiant != 0) {
                        //on peut changer la texture que si c'est un materiel différent
                        if (ImGui::Button("Charger Texture Albedo")){
                        const char* filtres[4] = { "*.jpeg","*.jpg","*.png","*.exr" };
                        const char* cheminChoisi = tinyfd_openFileDialog(
                            "Texture Albedo", //titre
                            "",                 //chemin par défaut
                            4, filtres,        //filtres d'extension
                            "Texture (.png, .jpg, .exr)",   //fescription
                            0                  //sélection multiple activéé
                        );
                        if(cheminChoisi != nullptr){//si on a choisi un fichier
                            banque->ChargerTextureAlbedo(mat_actuel->identifiant, cheminChoisi);
                            Les_variables.flag_changements = true;
                            TraceLog(LOG_INFO, "Fichier donné.");
                        }
                    }
                    ImGui::SameLine();
                    if(mat_actuel->textureAlbedo.id != 0){
                        ImGui::Text("Texture chargée");
                    }else{
                        ImGui::Text("Aucune texture");
                    }
                    ImGui::Spacing();
                    //bouton en rouge
                    ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(0.0f, 0.6f, 0.6f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)ImColor::HSV(0.0f, 0.7f, 0.7f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)ImColor::HSV(0.0f, 0.8f, 0.8f));
                        if (ImGui::Button("Supprimer ce Matériau")) {
                            //supprime le matériau de la banque + unload texture
                            banque->Nettoyer_Materiau(mat_actuel->identifiant);
                            //assigne le matériau par défaut à objet sélectionné
                            objet->id_materiau = 0;
                            Les_variables.flag_changements = true;
                        }
                        //faut retirer les couleurs personnalisées du bouton
                        ImGui::PopStyleColor(3);

                    ImGui::Unindent();
                }

        }
}

void Dessiner_Inspecteur(SceneManager& La_scene, EditorContext& Les_variables, Parametres& Les_parametres, RenderTexture2D &texture_preview){
    //recuperation des variables etc
    std::vector<SceneNode*> noeuds_selectione = La_scene.GetSelection();
    //plus de Begin ici, c'est dessiné dans l'onglet Attributs du panneau de droite
    if (!noeuds_selectione.empty()){
        //affiche le ou les noms des objets tout en haut
        //faut voir on fait quoi si on a plusieurs objets on affiche la propriété d'un seul ?
        if(noeuds_selectione.size() > 1){
            //si on a plus d'un element alors faut faire le cas N elements
            ImGui::Text("%d éléments Selectionné", (int)noeuds_selectione.size());
            ImGui::Separator();
        }else{
            if(noeuds_selectione[0] != nullptr){

                ImGui::TextWrapped("Modification de : %s", noeuds_selectione[0]->nom.c_str());
                ImGui::Separator();

                // sliders pour modifier dynamiquement les variables
            // TODO ajouter les bouton pour ajouter des objetsg ici aussi
            //un if par ligne sinon avec || les autres s'affichent pas quand on modifie la premiere
            if (ImGui::DragFloat3("Position", &noeuds_selectione[0]->position.x, 0.1f)) Les_variables.flag_changements = true;
            
            Vector3 rotAvant = noeuds_selectione[0]->rotation;
            if (ImGui::DragFloat3("Rotation", &noeuds_selectione[0]->rotation.x, 1.0f)) {
                Vector3 delta = Vector3Subtract(noeuds_selectione[0]->rotation, rotAvant);
                noeuds_selectione[0]->AppliquerRotationDelta(delta);
                Les_variables.flag_changements = true;
            }
            if (ImGui::DragFloat3("Taille",   &noeuds_selectione[0]->taille.x,   0.1f)) Les_variables.flag_changements = true;
            ImGui::Separator();

            if (noeuds_selectione[0]->GetType() == "ConeNode") {
                ConeNode* objet = static_cast<ConeNode*>(noeuds_selectione[0]);
                ImGui::Text("Propriétés du Cône");

                if (ImGui::DragFloat("Rayon", &objet->radius, 0.05f, 0.01f, 100.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            
                if (ImGui::DragFloat("Hauteur", &objet->height, 0.05f, 0.01f, 100.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            
                if (ImGui::DragInt("Faces", &objet->slices, 0.2f, 3, 128)) {
                    //secu
                    if (objet->slices < 3) objet->slices = 3;
                
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            }else if (noeuds_selectione[0]->GetType() == "SphereNode") {
                SphereNode* objet = static_cast<SphereNode*>(noeuds_selectione[0]);
                ImGui::Text("Propriétés du Cône");

                if (ImGui::DragFloat("Rayon", &objet->rayon, 0.05f, 0.01f, 100.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            
                if (ImGui::DragInt("Ring", &objet->ring, 0.2f, 3, 128)) {
                    //secu
                    if (objet->ring < 3) objet->ring = 3;
                
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
                if (ImGui::DragInt("Faces", &objet->slices, 0.2f, 3, 128)) {
                    //secu
                    if (objet->slices < 3) objet->slices = 3;
                
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
                
            }else if (noeuds_selectione[0]->GetType() == "CylinderNode") {
                CylinderNode* objet = static_cast<CylinderNode*>(noeuds_selectione[0]);
                ImGui::Text("Propriétés du Cylindre");

                if (ImGui::DragFloat("Rayon", &objet->radius, 0.05f, 0.01f, 100.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            
                if (ImGui::DragFloat("Hauteur", &objet->height, 0.05f, 0.01f, 100.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            
                if (ImGui::DragInt("Faces", &objet->slices, 0.2f, 3, 128)) {
                    //secu
                    if (objet->slices < 3) objet->slices = 3;
                
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            }
            else if (noeuds_selectione[0]->GetType() == "PlaneNode") {
                PlaneNode* objet = static_cast<PlaneNode*>(noeuds_selectione[0]);
                ImGui::Text("Propriétés du Plan");

                if (ImGui::DragFloat("Largeur", &objet->width, 0.1f, 0.01f, 0.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
                //c'est chiant on a pas les limites tres grandes
                if (ImGui::DragFloat("Longeur", &objet->length, 0.1f, 0.01f, 0.0f, "%.2f")) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            
                if (ImGui::DragInt("Résolution X", &objet->resX, 0.2f, 1, 2048)) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
                if (ImGui::DragInt("Résolution Z", &objet->resZ, 0.2f, 1, 2048)) {
                    objet->ReconstruireMesh();
                    Les_variables.flag_changements = true;
                }
            }else if(noeuds_selectione[0]->GetType() == "ModeleNode"){
                ModeleNode* objet = static_cast<ModeleNode*>(noeuds_selectione[0]);
                ImGui::Text("Propriétés du Modèle");
                    if (ImGui::Button("Ouvrir modele 3D")) {
                        const char* filtres[4] = { "*.glb","*.gltf","*.obj","*.vox"};
                        const char* cheminChoisi = tinyfd_openFileDialog(
                            "Ouvrir un modele", //titre
                            "",                 //chemin par défaut
                            4, filtres,        //filtres d'extension
                            "Fichiers model",   //fescription
                            0                  //sélection multiple désactivée
                        );

                        if (cheminChoisi != NULL) {
                            objet->ChargerFichier3D(cheminChoisi, Les_variables.gestionnaire_modeles);
                            Les_variables.flag_changements = true;
                        }
                    }

            }
            if(noeuds_selectione[0]->GetType() == "LightNode"){
                //on a une lumière
                LightNode* objet = static_cast<LightNode*>(noeuds_selectione[0]);
                ImGui::Text("Propriétés de la Lumière");
                //la couleur
                if (ImGui::ColorEdit3("Couleur", &objet->couleur_lumiere.x)) {
                    Les_variables.flag_changements = true;
                }

                // Le slider d'intensité
                if (ImGui::DragFloat("Rayon", &objet->intensite, 0.05f, 0.0f, -1.0f)) {
                    Les_variables.flag_changements = true;
                }

                if (ImGui::Checkbox("Allumée", &objet->est_allume)) {
                    Les_variables.flag_changements = true;
                }

                if(ImGui::DragFloat("Puissance", &objet->puissance, 0.1f, 0.0f, -1.0f)){
                    Les_variables.flag_changements = true;
                }

            }else if(noeuds_selectione[0]->GetType() == "SoleilNode"){
                //le soleil
                SoleilNode* objet = static_cast<SoleilNode*>(noeuds_selectione[0]);

                //if (ImGui::DragFloat3("Direction", &objet->rotation.x, 0.1f, 0.0f, -1.0f)) {
                //    if (objet->rotation.x == 0 && objet->rotation.y == 0 && objet->rotation.z == 0) {
                //        objet->rotation = {0.0f, -1.0f, 0.0f}; // par défaut vers le bas
                //    }
                //    Les_variables.flag_changements = true;
                //}
                //Vector3 rotAvant = objet->rotation;
                //if (ImGui::DragFloat3("Rotation", &objet->rotation.x, 1.0f)) {
                //    Vector3 delta = Vector3Subtract(objet->rotation, rotAvant);
                //    objet->AppliquerRotationDelta(delta);
                //    Les_variables.flag_changements = true;
                //}
                if (ImGui::Button("Reset")) {
                    objet->SetRotationEuler({0.0f, 0.0f, 0.0f});
                    Les_variables.flag_changements = true;
                }
                

                if (ImGui::ColorEdit3("Couleur", &objet->couleur_lumiere.x)) {
                    Les_variables.flag_changements = true;
                }

                if(ImGui::DragFloat("Puissance", &objet->puissance, 0.1f, 1.0f,0.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Ombre Max", &objet->far_ombre, 0.1f, 1.0f,0.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Ombre Min", &objet->near_ombre, 0.1f, 1.0f, 0.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragInt("Résolution", &objet->res_shadowmap, 1,0, INT32_MAX)){
                    Les_variables.flag_changements = true;
                    objet->changement_shadowmap();
                }
                
                

                if (ImGui::Checkbox("Allumée", &objet->est_allume)) {
                    Les_variables.flag_changements = true;
                }

            }
            else if(noeuds_selectione[0]->GetType() == "SpotNode"){
                //spotlight
                SpotNode* objet = static_cast<SpotNode*>(noeuds_selectione[0]);

                //if (ImGui::DragFloat3("Direction", &objet->rotation.x, 0.1f, 0.0f, -1.0f)) {
                //    if (objet->rotation.x == 0 && objet->rotation.y == 0 && objet->rotation.z == 0) {
                //        objet->rotation = {0.0f, -1.0f, 0.0f}; // par défaut vers le bas
                //    }
                //    Les_variables.flag_changements = true;
                //}
                //Vector3 rotAvant = objet->rotation;
                //if (ImGui::DragFloat3("Rotation", &objet->rotation.x, 1.0f)) {
                //    Vector3 delta = Vector3Subtract(objet->rotation, rotAvant);
                //    objet->AppliquerRotationDelta(delta);
                //    Les_variables.flag_changements = true;
                //}
                if (ImGui::Button("Reset")) {
                    objet->SetRotationEuler({0.0f, 0.0f, 0.0f});
                    Les_variables.flag_changements = true;
                }

                if (ImGui::ColorEdit3("Couleur", &objet->couleur_lumiere.x)) {
                    Les_variables.flag_changements = true;
                }

                if(ImGui::DragFloat("Puissance", &objet->puissance, 0.1f, 0.0f, 100.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Ombre Max", &objet->far_ombre, 0.1f, 1.0f,0.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Ombre Min", &objet->near_ombre, 0.1f, 1.0f, 0.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Portée", &objet->porte, 0.1f, 0.0f, 100.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Angle", &objet->angle, 0.1f, 0.0f, 180.0f)){
                    Les_variables.flag_changements = true;
                }

                if (ImGui::Checkbox("Allumée", &objet->est_allume)) {
                    Les_variables.flag_changements = true;
                }

                if(ImGui::DragInt("Résolution", &objet->res_shadowmap, 1,0, INT32_MAX)){
                    Les_variables.flag_changements = true;
                    objet->changement_shadowmap();
                }

            }else if(noeuds_selectione[0]->GetType() == "AreaLightNode"){
                //AreaLight
                AreaLightNode* objet = static_cast<AreaLightNode*>(noeuds_selectione[0]);

                //if (ImGui::DragFloat3("Direction", &objet->rotation.x, 0.1f, 0.0f, -1.0f)) {
                //    if (objet->rotation.x == 0 && objet->rotation.y == 0 && objet->rotation.z == 0) {
                //        objet->rotation = {0.0f, -1.0f, 0.0f}; // par défaut vers le bas
                //    }
                //    Les_variables.flag_changements = true;
                //}
                if (ImGui::Button("Reset")) {
                    objet->SetRotationEuler({0.0f, 0.0f, 0.0f});
                    Les_variables.flag_changements = true;
                }
                

                if (ImGui::ColorEdit3("Couleur", &objet->couleur_lumiere.x)) {
                    Les_variables.flag_changements = true;
                }

                if(ImGui::DragFloat("Puissance", &objet->puissance, 0.1f, 0.0f, 100.0f)){
                    Les_variables.flag_changements = true;
                }
                if(ImGui::DragFloat("Portée", &objet->porte, 0.1f, 0.0f, 100.0f)){
                    Les_variables.flag_changements = true;
                }

                if (ImGui::Checkbox("Allumée", &objet->est_allume)) {
                    Les_variables.flag_changements = true;
                }

            }

            else if(noeuds_selectione[0]->GetType() == "Camera3D"){
                CameraNode* objet = static_cast<CameraNode*>(noeuds_selectione[0]);
                ImGui::Text("Apercu Camera :");
                ImGui::Checkbox("Active : ", &objet->active);
                //ImVec2(0,1) et (1,0) c'est pour inverser l'image verticalement (probleme OpenGL/Raylib)
                float largeurFenetre = ImGui::GetContentRegionAvail().x;
                float ratio = (float)Les_parametres.res_preview_y / (float)Les_parametres.res_preview_x;
                float hauteurCalculee = largeurFenetre * ratio;

            ImGui::Image((ImTextureID)(size_t)texture_preview.texture.id,
                         ImVec2(largeurFenetre, hauteurCalculee),
                         ImVec2(0, 1),  // UV min (Inversé Y)
                         ImVec2(1, 0)); // UV max (Inversé Y)
            }else{
                Dessiner_Materiaux_Manager(La_scene, Les_variables, noeuds_selectione);
            }
            }else{
                ImGui::TextColored(ImVec4(1, 0, 0, 1), "ERREUR FATALE : Pointeur NULL !");
            }
        }

        // Pour la couleur, c'est un peu plus complexe car ImGui utilise des floats (0.0 à 1.0)
        // et Raylib des unsigned char (0 à 255), on fera ça plus tard si tu veux.
    }
    else
    {
        ImGui::Text("Aucun objet selectionné");
    }
}

void Dessiner_ControlesCamera(Camera3D& cameraEditeur, EditorContext& Les_variables){
    //la partie caméra
    // la progress bar stylée qui apparait si on commence à maintenir le clic faut la changer ?
    if (!Les_variables.modeFlyActif && Les_variables.tempsMaintien > 0.0f){
        // recup le centre de l'ecant
        float centreX = GetScreenWidth() / 2.0f;
        float centreY = GetScreenHeight() / 2.0f;

        // ImGui place la prochaine fenêtre au centre
        ImGui::SetNextWindowPos({centreX, centreY}, ImGuiCond_Always, {0.5f, 0.5f});

        // desactivation de tous
        ImGuiWindowFlags flagsFlottant = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar;

        // ouvre la fenêtre fantôme
        ImGui::Begin("BarreChargement", nullptr, flagsFlottant);

        // dessin de la barre issue #4
        ImGui::ProgressBar(Les_variables.tempsMaintien / Les_variables.tempsExige, {150.0f, 15.0f});
        ImGui::End();
    }
    //meme si la fenetre est cachée la camera doit pouvoir bouger
    if (Les_variables.modeFlyActif){
        UpdateCamera(&cameraEditeur, Les_variables.modeCameraActif);
    }
    if (afficher_controle_camera){
    ImGui::Begin("Contrôle Caméra", &afficher_controle_camera);
    ImGui::Text("Mode de déplacement :");
    if (!Les_variables.modeFlyActif){
        if (ImGui::RadioButton("Première Personne (FPS)", Les_variables.modeCameraActif == CAMERA_FIRST_PERSON))
        {
            Les_variables.modeCameraActif = CAMERA_FIRST_PERSON;
        }
        if (ImGui::RadioButton("Caméra Libre (Free)", Les_variables.modeCameraActif == CAMERA_FREE))
        {
            Les_variables.modeCameraActif = CAMERA_FREE;
        }
        if (ImGui::RadioButton("Caméra Orbitale (Orbital)", Les_variables.modeCameraActif == CAMERA_ORBITAL))
        {
            Les_variables.modeCameraActif = CAMERA_ORBITAL;
        }
        if (ImGui::RadioButton("Troisième Personne (TPS)", Les_variables.modeCameraActif == CAMERA_THIRD_PERSON))
        {
            Les_variables.modeCameraActif = CAMERA_THIRD_PERSON;
        }
    }

    ImGui::Separator();
    //ImGui::Text("Maintiens le Clic Droit pour bouger"); plus besoin
    ImGui::End();
    }

    // pour changer le type de la caméra
    if (afficher_type_camera){
    ImGui::Begin("Type de caméra", &afficher_type_camera);
    //les 2 boutons se partagent la largeur, celui actif en bleu
    float largeur_bouton = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    if (Les_variables.perspect) ImGui::PushStyleColor(ImGuiCol_Button, ACCENT);
    bool clic_perspective = ImGui::Button("Perspective", {largeur_bouton, 0.0f});
    if (Les_variables.perspect) ImGui::PopStyleColor();
    if (clic_perspective){
        // si on clique sur ce bouton ça change le mode
        if (!Les_variables.perspect)
        {
            Les_variables.perspect = true;
            Les_variables.orto = false;
            Les_variables.type_projection_camera = CAMERA_PERSPECTIVE;
            // on met a jour la perspective
            cameraEditeur.projection = Les_variables.type_projection_camera;
        }
    }
    ImGui::SameLine();
    if (Les_variables.orto) ImGui::PushStyleColor(ImGuiCol_Button, ACCENT);
    bool clic_ortho = ImGui::Button("Orthogonal", {largeur_bouton, 0.0f});
    if (Les_variables.orto) ImGui::PopStyleColor();
    if (clic_ortho){ // TODO issue #6
        // idem ici
        if (!Les_variables.orto)
        {
            Les_variables.orto = true;
            Les_variables.perspect = false;
            Les_variables.type_projection_camera = CAMERA_ORTHOGRAPHIC;
            // on met a jour la perspective
            cameraEditeur.projection = Les_variables.type_projection_camera;
        }
    }

    ImGui::End();
    }
}

void Dessiner_ApercuCode(SceneManager& La_scene, EditorContext& Les_variables, Parametres& Les_parametres){
    //le code genere
    if(Les_variables.flag_changements){
        //si on a eu un changement on augmente le compteur
        Les_variables.compteurModifs++;
        std::cout << "Modifications : " << Les_variables.compteurModifs << "/" << Les_parametres.limiteSauvgarde << std::endl;    //faut regenerer le code
        Les_variables.code_preview = GenererCodeComplet(La_scene.GetNodes(),&La_scene.banque_materiaux,&La_scene.shaderManager,&La_scene.banque_modeles,Les_variables);//on donne à manger tous les noeuds de la scene
        Les_variables.flag_changements = false; //faut penser à le rebaisser le flag hein
    }
    if(Les_variables.compteurModifs >= Les_parametres.limiteSauvgarde){
        //la je peut lancer la sauvgarde
        La_scene.SauvegarderProjet("autosave.json");
        Les_variables.compteurModifs = 0;
    }
    //le code et la sauvegarde continuent meme si la fenetre est cachée
    if (!afficher_code) return;
    ImGui::Begin("Appercu code", &afficher_code);
    std::string code_buf = Les_variables.code_preview;
    if(code_buf.empty()) code_buf = "";//le buffer pour l'api
    //prend toute la place de la fenetre et suit sa taille
    ImGui::InputTextMultiline("##code", &code_buf[0], code_buf.size()+1, ImVec2(-FLT_MIN, -FLT_MIN), ImGuiInputTextFlags_ReadOnly);
    ImGui::End();
}

void Dessiner_Materiaux_Manager(SceneManager& La_scene, EditorContext& Les_variables, DataMateriel *mat_actuel){
    if (mat_actuel != nullptr) {

        if (ImGui::BeginCombo("Shader du Matériau", mat_actuel->nom_shader_actuel.c_str())) {

            //parcourt du dictionnaire (clé = nom_shader, valeur = shader_obj)
            for (auto const& [nom_shader, shader_obj] : La_scene.shaderManager.dictionnaire_shaders) {

                bool est_selectionne = (mat_actuel->nom_shader_actuel == nom_shader);

                //la clé (le nom) dans la liste
                if (ImGui::Selectable(nom_shader.c_str(), est_selectionne)) {
                    mat_actuel->nom_shader_actuel = nom_shader;
                    Les_variables.flag_changements = true;
                }

                if (est_selectionne) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }
}

void Dessiner_EditeurShader(SceneManager& La_scene, EditorContext& Les_variables){
    //plus de Begin ici, c'est dessiné dans l'onglet Shader du panneau de droite

    if (ImGui::Button("ouvrir dossier shader",ImVec2(-1,20))) {
        const char* filtres[2] = { "*.fs","*.vs" };//voir pour envoyer 2 fichier en meme temps ou 1 si besoin
        const char* cheminChoisi = tinyfd_openFileDialog(
            "ouvrir un shader", //titre
            "",                 //chemin par défaut
            2, filtres,        //filtres d'extension
            "ShadeFichiers Shader (.fs, .vs)",   //fescription
            0                  //sélection multiple desactivée pour simplifier pour l'instant TODO
        );

        if (cheminChoisi != NULL) {
            std::string chemin(cheminChoisi);

            //lecture fichier shader
            std::ifstream fichier(chemin);
            if(fichier.is_open()){
                std::stringstream buffer;
                buffer << fichier.rdbuf();

                if(chemin.find(".fs") != std::string::npos){
                    Les_variables.codeFragmentShader = buffer.str();
                }else if(chemin.find(".vs") != std::string::npos){
                    Les_variables.codeVertexShader = buffer.str();
                }
                size_t position_separateur = chemin.find_last_of("/\\");//le separateur c'est pour choper le nom du fichier
                if (position_separateur == std::string::npos){
                    Les_variables.nom_nouveau_shader = chemin;
                }else{
                    Les_variables.nom_nouveau_shader = chemin.substr(position_separateur + 1);
                }
            }
        }
    }

    ImGui::Text("Nom du shader dans la banque :");
    //secu place dans les scting
    Les_variables.nom_nouveau_shader.resize(64);
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputText("###nom_shader", &Les_variables.nom_nouveau_shader[0], 64);
    ImGui::Text("Code Fragment Shader :");
    Les_variables.codeFragmentShader.resize(8192); //alloc 8Ko pour le texte shader TODO voir pour augmenter
    //on garde la place du bouton compiler en dessous
    float hauteur_bouton = 30.0f;
    float hauteur_code = ImGui::GetContentRegionAvail().y - hauteur_bouton - ImGui::GetStyle().ItemSpacing.y;
    if (hauteur_code < 100.0f) {
        hauteur_code = 100.0f;
    }
    ImGui::InputTextMultiline("###code_fs", &Les_variables.codeFragmentShader[0], 8192, ImVec2(-1, hauteur_code));
    //compil
    if(ImGui::Button("Compiler et Appliquer", ImVec2(-1, hauteur_bouton))){
        //clean la string
        std::string nom_propre = std::string(Les_variables.nom_nouveau_shader.c_str());
        //def chemin de sauvgarde
        std::string chemin_sauvegarde_fs = "Assets/" + nom_propre + ".fs";
        //Secu
        if (chemin_sauvegarde_fs.find(".fs") == std::string::npos){
            chemin_sauvegarde_fs += ".fs";
        }
        //ecriture fichier sur ordinateur
        std::ofstream fichier_fs(chemin_sauvegarde_fs);
        if (fichier_fs.is_open()) {
            //insersion code shader dans fichier
            fichier_fs << Les_variables.codeFragmentShader.c_str();
            fichier_fs.close();
            std::cout << "Fichier physique créé/mis à jour : " << chemin_sauvegarde_fs << std::endl;
        } else {
            std::cout << "Erreur : Impossible de créer le fichier " << chemin_sauvegarde_fs << " (Le dossier 'Assets' existe ?)" << std::endl;
        }
        //compil shader dans RAM
        if(La_scene.shaderManager.ChargerShaderDepuisTexte( nom_propre, Les_variables.codeVertexShader.c_str(), Les_variables.codeFragmentShader.c_str())){
            for(auto & noeud : La_scene.GetSelection()){
                DataMateriel* mat = La_scene.banque_materiaux.GetMateriau(noeud->id_materiau);
                if(mat != nullptr){
                    mat->nom_shader_actuel = nom_propre;
                }
            }
        }
    }
}

//panneau de droite : l'inspecteur et le shader dans des onglets
void Dessiner_PanneauDroite(SceneManager& La_scene, EditorContext& Les_variables, Parametres& Les_parametres, RenderTexture2D& texture_preview){
    if (!afficher_inspecteur) return;
    ImGui::Begin("Inspecteur", &afficher_inspecteur);
    //les champs suivent la largeur de la fenetre et gardent de la place pour leur nom a droite
    float largeur_fenetre = ImGui::GetContentRegionAvail().x;
    float place_nom = ImGui::GetFontSize() * 9.0f;
    float largeur_champ = largeur_fenetre - place_nom;
    if (largeur_champ < largeur_fenetre * 0.5f) {
        largeur_champ = largeur_fenetre * 0.5f; //fenetre etroite : moitié champ moitié nom
    }
    ImGui::PushItemWidth(largeur_champ);
    if (ImGui::BeginTabBar("OngletsDroite")){
        if (ImGui::BeginTabItem("Attributs")){
            Dessiner_Inspecteur(La_scene, Les_variables, Les_parametres, texture_preview);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Shader")){
            Dessiner_EditeurShader(La_scene, Les_variables);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::PopItemWidth();
    ImGui::End();
}

//ancien :
/*
            Les_variables.nom_nouveau_shader =
            if (position_separateur != std::string::npos) {
            //si un '|', on a plusieurs fichiers
            std::string fichier1 = chemin.substr(0, position_separateur);
            std::string fichier2 = chemin.substr(position_separateur + 1);

            //tinyfd garantit pas l'ordre des fichiers fonc faut check lequel est le .vs et lequel est le .fs
            std::string cheminVS = (fichier1.find(".vs") != std::string::npos) ? fichier1 : fichier2;//un ternaire pour voir si il est dedans
            std::string cheminFS = (fichier1.find(".fs") != std::string::npos) ? fichier1 : fichier2;

            La_scene.shaderManager.ChargerShaders(cheminVS, cheminFS);
            std::cout << "Shaders charges : " << cheminVS << " et " << cheminFS << std::endl;//debut pour moi
        }
        else {
            //si pas de '|', l'utilisateur a choisi qu'un seul fichier donc l'ature c'est un shader pas dafaut
            if (chemins.find(".fs") != std::string::npos) {
                std::cout << "Fragment Shader seul charge : " << chemins << std::endl;
                //le Vertex par défaut de Raylib
                La_scene.shaderManager.ChargerShaders("", chemins);
            }
            else if (chemins.find(".vs") != std::string::npos) {
                std::cout << "Vertex Shader seul charge : " << chemins << std::endl;
                La_scene.shaderManager.ChargerShaders(chemins, "");
            }
        }
    }
    }
    ImGui::Text("Fragment shader :");

    ImGui::InputTextMultiline("###code_fs",&Les_variables.codeFragmentShader[0],4096,ImVec2(ImGui::GetContentRegionAvail().x,200)); //TODO voir si on peut pas augmenter la limite


    //rendu du champ de text
    ImGui::InputText("Nom du shader", &Les_variables.nom_nouveau_shader[0], 64);
    //si on clique sur le bouton :
    if(ImGui::Button("Compiler et Appliquer", ImVec2(-1,30))){
        const char * defaultVS = "";//c'est le shader vs de base de raylib
        if(La_scene.shaderManager.ChargerShaderDepuisTexte( Les_variables.nom_nouveau_shader, Les_variables.codeVertexShader, Les_variables.codeFragmentShader)){
            Shader le_nouveau_shader = La_scene.shaderManager.dictionnaire_shaders[Les_variables.nom_nouveau_shader];
            //faut pas crée dans le dico si il existe pas ?

            for(auto & noeud : La_scene.GetSelection()){//pour les objets selectione

                DataMateriel *mat = La_scene.banque_materiaux.GetMateriau(noeud->id_materiau);
                mat->nom_shader_actuel = Les_variables.nom_nouveau_shader;
                std::cout << "shader applique au elements selectione" << std::endl;
            }
        }
    }
    ImGui::End();
    */

void Initialiser_Logs(EditorContext* contexte_cible){
    contexte_global_pour_les_logs = contexte_cible;
}

void Fonction_Log(int type_message, const char *texte, va_list arguments){
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), texte, arguments);

    if (contexte_global_pour_les_logs == nullptr) return;

    auto& logs = contexte_global_pour_les_logs->liste_log;

    //valeur par défaut si le pointeur est pas encore prêt
    size_t max_lignes = (nb_lignes_max_console != nullptr) ? *nb_lignes_max_console : 200;

    while (!logs.empty() && logs.size() >= max_lignes) {
        logs.erase(logs.begin());
    }
    logs.push_back(buffer);
    contexte_global_pour_les_logs->defiler_log = true;
}

void Dessiner_Console(SceneManager& La_scene, EditorContext& Les_variables){
    if (!afficher_console) return; //les logs sont quand meme enregistrés
    ImGui::Begin("Console", &afficher_console);
    ImGui::BeginChild("ZoneLogs",ImVec2(0,0), true);
    for(auto & ligne : Les_variables.liste_log){
        ImGui::TextUnformatted(ligne.c_str());
    }
    if(Les_variables.defiler_log){
        ImGui::SetScrollHereY(1.0f);
        Les_variables.defiler_log = false;
    }
    ImGui::EndChild();
    ImGui::End();
}

void Gerer_gizmo(Camera3D& camera, SceneManager& La_scene, EditorContext& Les_variables){
    std::vector<SceneNode*> selection = La_scene.GetSelection();
    if (selection.empty()) return;
    SceneNode* noeud = selection[0];

    ImGuizmo::BeginFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2((float)GetScreenWidth(), (float)GetScreenHeight()));
    ImGui::Begin("Gizmo_Fenetre", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoInputs);

    ImGuizmo::SetOrthographic(false);
    //ImGuizmo::SetDrawlist();
    ImGuizmo::SetRect(0, 0, GetScreenWidth(), GetScreenHeight());

    // --- LES LIGNES MANQUANTES SONT ICI ---
    Matrix matView = MatrixLookAt(camera.position, camera.target, camera.up);
    float aspect = (float)GetScreenWidth() / (float)GetScreenHeight();
    Matrix matProj = MatrixPerspective(camera.fovy * DEG2RAD, aspect, 0.01f, 1000.0f);

    float16 viewFloat = MatrixToFloatV(matView);
    float16 projFloat = MatrixToFloatV(matProj);
    // --------------------------------------

    float translation[3] = { noeud->position.x, noeud->position.y, noeud->position.z };
    float rotation[3]    = { noeud->rotation.x, noeud->rotation.y, noeud->rotation.z };
    float scale[3]       = { noeud->taille.x, noeud->taille.y, noeud->taille.z };

    float16 modelFloat;
    ImGuizmo::RecomposeMatrixFromComponents(translation, rotation, scale, modelFloat.v);
    //l'outil choisi dans la barre
    Les_variables.gizmo_operation = operation_gizmo;
    Les_variables.gizmo_mode = mode_gizmo;
    ImGuizmo::Manipulate(
        viewFloat.v,
        projFloat.v,
        Les_variables.gizmo_operation, // (TRANSLATE, ROTATE, SCALE)
        Les_variables.gizmo_mode, // (WORLD, LOCAL)
        modelFloat.v
    );

    if (ImGuizmo::IsUsing()) {
        ImGuizmo::OPERATION operationActuelle = Les_variables.gizmo_operation;
        ImGuizmo::DecomposeMatrixToComponents(modelFloat.v, translation, rotation, scale);
        if (operationActuelle == ImGuizmo::TRANSLATE) {
            noeud->position = { translation[0], translation[1], translation[2] };
        }else if (operationActuelle == ImGuizmo::ROTATE) {
            noeud->rotation = { rotation[0], rotation[1], rotation[2] };
            //extraction directe du Quaternion sans passer par les angles d'Euler
            float sx = (fabsf(scale[0]) > 0.0001f) ? scale[0] : 1.0f;
            float sy = (fabsf(scale[1]) > 0.0001f) ? scale[1] : 1.0f;
            float sz = (fabsf(scale[2]) > 0.0001f) ? scale[2] : 1.0f;
            Matrix rotMat = {
                modelFloat.v[0] / sx, modelFloat.v[4] / sy, modelFloat.v[8]  / sz, 0.0f,
                modelFloat.v[1] / sx, modelFloat.v[5] / sy, modelFloat.v[9]  / sz, 0.0f,
                modelFloat.v[2] / sx, modelFloat.v[6] / sy, modelFloat.v[10] / sz, 0.0f,
                0.0f,                 0.0f,                 0.0f,                  1.0f
            };
            noeud->orientation = QuaternionNormalize(QuaternionFromMatrix(rotMat));
        }else if (operationActuelle == ImGuizmo::SCALE) {
            noeud->taille = { scale[0], scale[1], scale[2] };
        }

        Les_variables.flag_changements = true;
    }

    ImGui::End();
}


void gere_interface(SceneManager& La_scene, Camera3D& cameraEditeur, EditorContext& Les_variables, Parametres& Les_parametres, RenderTexture2D& texture_preview){
    nb_lignes_max_console = &Les_parametres.nb_lignes_max_console;
    //le theme une seule fois
    static bool premiere_fois = true;
    if (premiere_fois){
        Charger_Apparence();
        Appliquer_Theme();
        premiere_fois = false;
    }
    rlImGuiBegin();
    //raycasting
    La_scene.Gerer_pointeur(cameraEditeur);
    Gerer_Raccourcis(La_scene, Les_variables);
    Gerer_gizmo(cameraEditeur, La_scene, Les_variables);
    Dessiner_MenuPrincipale(La_scene, Les_variables, Les_parametres);
    Dessiner_BarreOutils();
    Dessiner_Hierarchie(La_scene, Les_variables);
    Dessiner_PanneauDroite(La_scene, Les_variables, Les_parametres, texture_preview);
    Dessiner_ControlesCamera(cameraEditeur, Les_variables);
    Dessiner_ApercuCode(La_scene, Les_variables, Les_parametres);
    Dessiner_Console(La_scene, Les_variables);
    Dessiner_Boutons_Ajouts(La_scene, Les_variables);

    //si la taille de la fenetre change (plein ecran etc) on range tout
    static int ancienne_largeur = 0;
    static int ancienne_hauteur = 0;
    if (GetScreenWidth() != ancienne_largeur || GetScreenHeight() != ancienne_hauteur) {
        ancienne_largeur = GetScreenWidth();
        ancienne_hauteur = GetScreenHeight();
        ranger_fenetres = true;
    }
    //pareil si on ouvre ou ferme une fenetre (menu ou croix)
    static bool ancien_controle_camera = afficher_controle_camera;
    static bool ancien_type_camera = afficher_type_camera;
    static bool ancien_code = afficher_code;
    static bool ancien_console = afficher_console;
    static bool ancien_outliner = afficher_outliner;
    static bool ancien_inspecteur = afficher_inspecteur;
    static bool ancien_ajouts = afficher_ajouts;
    if (afficher_controle_camera != ancien_controle_camera || afficher_type_camera != ancien_type_camera ||
        afficher_code != ancien_code || afficher_console != ancien_console ||
        afficher_outliner != ancien_outliner || afficher_inspecteur != ancien_inspecteur ||
        afficher_ajouts != ancien_ajouts) {
        ancien_controle_camera = afficher_controle_camera;
        ancien_type_camera = afficher_type_camera;
        ancien_code = afficher_code;
        ancien_console = afficher_console;
        ancien_outliner = afficher_outliner;
        ancien_inspecteur = afficher_inspecteur;
        ancien_ajouts = afficher_ajouts;
        ranger_fenetres = true;
    }
    //a la fin car les fenetres doivent deja exister
    if (ranger_fenetres) {
        Ranger_Fenetres();
        ranger_fenetres = false;
    }
    rlImGuiEnd();
}