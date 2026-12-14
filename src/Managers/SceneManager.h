#include "../Noeuds/SceneNode.h"
#include "../json.hpp"
#include"imgui.h"
#include "../utils.h"
#include <algorithm>//pour les operation sur le vecteur
#include <unordered_map>

#include "ShaderManager.h"
#include "MaterialManager.h"
#include "ModelManager.h"
#include "../Noeuds/LightNode.h"
#include "../Noeuds/LumiereOmbreNode.h"
#include "../Noeuds/SoleilNode.h"
#include "../Noeuds/SpotNode.h"
#include "../Noeuds/AreaLightNode.h"
#include "../Animation.h"

#pragma once
/*
classe pour gerer la scene qui va permettre d'ajouter ou suprimer des noeuds

*/
class SceneManager{
    private:
    //pour stoquer les noeuds
    std::vector<std::unique_ptr<SceneNode>> sceneNodes;
    //le pointeur pour choisir un noeuds specifique
    std::vector<SceneNode*> noeudSelectionne;
    public:
        ManagerMateriel banque_materiaux;//la banque des materiaux
        ShaderManager shaderManager;//les shaders
        ManagerModele banque_modeles;//pour stoquer les modeles
        AnimationClip clip_actif;//TODO passer en vecteur pour plusieurs animation d'objets
        void       CapturerClesTransformSelection();
        void       MettreAJourAnimation();
        void       GenererOmbres(EditorContext& variables);//pour gerer les ombres
        void       DrawScene(EditorContext& variables, bool drawGizmos); //une boucle qui parcours les noeuds et les dessines chacuns
        void       Update(Camera3D& camera_editeur, EditorContext& variables);//la fonction pour les animation shaders etc
        void       AjouterCube(); //ça ajoute un cube simplement
        void       AjouterSphere(); //ça ajoute une sphere simplement
        void       AjouterPlan();
        void       AjouterCylindre();
        void       AjouterCone();
        void       AjouterCamera3D(); //idem pour une caméra3D
        void       AjouterCamera2D(); //idem pour une caméra2D
        void       AjouterLight(); //ça ajoute une lumiere (pointlight)
        void       AjouterSoleil(); //ça ajoute un soleil
        void       AjouterSpot(); //ça ajoute un spot
        void       AjouterArea(); //ça ajoute une area
        void       AjouterModele();
        void       SupprimerSelection(); //pour enlever un noeud de la liste TODO faut faire attention à la mémoire
        
        //des getters pour que l'interface graphique accede aux bon noeuds etc
        std::vector<SceneNode*> GetSelection();
        void       SetSelection(SceneNode* noeud); //Permet à ImGui de dire "l'utilisateur a cliqué sur cet objet"
        void       ToggleSelection(SceneNode* noeud); //Permet de selectionner plusieurs elements avec ctrl + clic
        void       Deselectionne();//pour déséléctionner l'element courrant dans le vecteur
        const std::vector<std::unique_ptr<SceneNode>>& GetNodes() const;//renvoie une reference const vers le vecteur pour eviter que generercodecomplet copie tout
        //pour la sauvgarde
        void SauvegarderProjet(std::string cheminFichier);//parcour le vecteur d'objets et remplis le json
        void ChargerProjet(std::string cheminFichier);//vide la scene actuelle et remplis avec le json lu
        void Gerer_pointeur(Camera3D camera_editeur);
        void AjouterNoeud(std::unique_ptr<SceneNode> nouveau_noeud);
        void SupprimerNoeud(SceneNode* cible);
        void ViderScene();
};