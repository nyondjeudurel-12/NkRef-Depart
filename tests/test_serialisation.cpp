#include "NkRef/NkRefFile.h"

using namespace nkref;
using namespace nkentseu;

// Vérifie la sauvegarde et le rechargement d'une planche.
int main() {
    // Préparer une planche contenant une image.
    NkRefBoard board;
    NkString chemin;
    board.AddItem(NkVec2f{10.0f, 20.0f}, 100, 80, chemin);

    // Modifier quelques propriétés de l'image.
    board.items[0].scale = 1.5f;
    board.items[0].rotationDeg = 30.0f;
    board.items[0].opacity = 0.75f;
    board.items[0].mirrorX = true;

    // Préparer les octets d'une image de test.
    const uint8 imageData[] = {10, 20, 30, 40};
    NkRefFileImage image{imageData, sizeof(imageData)};

    // Ajouter un trait de crayon à la planche.
    NkRefStroke stroke;
    stroke.r = 255;
    stroke.g = 0;
    stroke.b = 0;
    stroke.widthWorld = 2.5f;
    stroke.points.PushBack(NkVec2f{1.0f, 2.0f});
    stroke.points.PushBack(NkVec2f{3.0f, 4.0f});
    board.strokes.PushBack(stroke);

    // Préparer la vue et sauvegarder la planche.
    NkRefView view;
    view.center = NkVec2f{5.0f, 6.0f};
    view.zoom = 2.0f;

    NkVector<uint8> donnees;
    NkRefSerialize(donnees, board, &image, view, true, false);

    // Vérifier que la sauvegarde contient des données.
    if (donnees.Size() == 0)
        return 1;

    // Recharger les données sauvegardées.
    NkVector<NkRefLoadedItem> imagesChargees;
    NkVector<NkRefStroke> traitsCharges;
    NkRefView vueChargee;
    bool themeCharge = false;
    bool grilleChargee = true;

    if (!NkRefDeserialize(donnees.Data(), donnees.Size(),
                          imagesChargees, traitsCharges, vueChargee,
                          themeCharge, grilleChargee))
        return 2;

    // Vérifier les propriétés de l'image et ses octets.
    if (imagesChargees.Size() != 1)
        return 3;

    if (imagesChargees[0].item.texW != 100 ||
        imagesChargees[0].item.texH != 80)
        return 4;

    if (imagesChargees[0].item.scale != 1.5f ||
        imagesChargees[0].item.rotationDeg != 30.0f)
        return 5;

    if (imagesChargees[0].src.Size() != sizeof(imageData))
        return 6;

    for (usize i = 0; i < sizeof(imageData); ++i) {
        if (imagesChargees[0].src[i] != imageData[i])
            return 7;
    }

    // Vérifier le trait, la vue et les préférences.
    if (traitsCharges.Size() != 1 ||
        traitsCharges[0].points.Size() != 2)
        return 8;

    if (vueChargee.center.x != 5.0f ||
        vueChargee.center.y != 6.0f ||
        vueChargee.zoom != 2.0f)
        return 9;

    if (!themeCharge || grilleChargee)
        return 10;

    // Vérifier que des données identiques donnent la même sauvegarde.
    NkVector<uint8> secondeSauvegarde;
    NkRefSerialize(secondeSauvegarde, board, &image, view, true, false);

    if (secondeSauvegarde.Size() != donnees.Size())
        return 11;

    for (usize i = 0; i < donnees.Size(); ++i) {
        if (secondeSauvegarde[i] != donnees[i])
            return 12;
    }

    // Vérifier la compatibilité avec un ancien fichier v1.
    NkVector<uint8> ancienneSauvegarde;

    // Copier les données du fichier actuel.
    for (usize i = 0; i < donnees.Size(); ++i)
        ancienneSauvegarde.PushBack(donnees[i]);

    // Simuler l'ancien octet réservé : zéro signifie grille affichée.
    ancienneSauvegarde[21] = 0;

    if (!NkRefDeserialize(ancienneSauvegarde.Data(),
                          ancienneSauvegarde.Size(),
                          imagesChargees, traitsCharges, vueChargee,
                          themeCharge, grilleChargee))
        return 16;

    // Vérifier que la grille est affichée après le chargement.
    if (!grilleChargee)
        return 17;

    // Vérifier qu'une signature incorrecte est rejetée.
    uint8 signatureOriginale = donnees[0];
    donnees[0] = 0;

    if (NkRefDeserialize(donnees.Data(), donnees.Size(),
                         imagesChargees, traitsCharges, vueChargee,
                         themeCharge, grilleChargee))
        return 14;

    // Restaurer la signature originale.
    donnees[0] = signatureOriginale;

    // Vérifier qu'une version inconnue est rejetée.
    uint8 versionOriginale = donnees[4];
    donnees[4] = 99;

    if (NkRefDeserialize(donnees.Data(), donnees.Size(),
                         imagesChargees, traitsCharges, vueChargee,
                         themeCharge, grilleChargee))
        return 15;

    // Restaurer la version originale.
    donnees[4] = versionOriginale;

    // Vérifier qu'une sauvegarde tronquée est rejetée.
    if (NkRefDeserialize(donnees.Data(), donnees.Size() - 1,
                         imagesChargees, traitsCharges, vueChargee,
                         themeCharge, grilleChargee))
        return 13;

    return 0;
}
