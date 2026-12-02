// A faire a chaque boucle : gestion de l alarme sonore de surchauffe Temp2
// Temp2 > 70 : 1 bip toutes les 3 s ; Temp2 > 80 : 2 bips brefs toutes les 2 s ; Temp2 > 90 : 3 bips brefs toutes les 1 s
// Priorite au seuil le plus haut. Pas de moyen d arreter les bips,
// arret uniquement quand Temp2 redescend sous 70 degres.
// Non bloquant : aucun delay(), l affichage et les boutons continuent.
// Le haut-parleur n est touche QUE pendant un bip ; apres chaque bip le DAC
// est remis a 0 (M5.Speaker.write(0)) : aucun gresillement hors alarme.

const unsigned long DUREE_BIP  = 80;   // bip bref, en ms
const unsigned long INTER_BIP  = 140;  // pause entre 2 bips d une meme salve
const unsigned long PERIODE_ALARME[4] = {0, 3000UL, 2000UL, 1000UL};
const int           NB_BIPS[4]        = {0, 1, 2, 3};

void gestionAlarmeT2 () {
  static unsigned long debutSalve = 0;   // debut de la salve en cours
  static int  niveauActuel = 0;         // 0 = aucune, 1..3 = seuil en cours
  static bool bipOn = false;            // speaker actuellement actif

  // 1) determination du niveau, priorite au seuil le plus haut
  int niveau;
  if      (Temp2 > 90) {niveau = 3; M5.Speaker.setVolume(11);}   // tres fort
  else if (Temp2 > 80) {niveau = 2; M5.Speaker.setVolume(6);}    // moyen
  else if (Temp2 > 70) {niveau = 1; M5.Speaker.setVolume(3);}    // faible
  else              niveau = 0;   // Temp2 <= 70 : silence

  if (niveau == 0) {
    if (bipOn) {                       // fin propre du dernier bip entame
      M5.Speaker.mute();                // sortie PWM a 0 = zero gresillement, reste compatible tone()
      bipOn = false;
    }
    return;                            // hors alarme : on ne touche pas au speaker
  }

  // 2) en avant d une salve ?
  unsigned long maintenant = millis();
  unsigned long pas = DUREE_BIP + INTER_BIP;
  if (niveau != niveauActuel || (maintenant - debutSalve) >= PERIODE_ALARME[niveau]) {
    niveauActuel = niveau;
    debutSalve   = maintenant;
  }

  // 3) position dans la salve : le bip k occupe [k*pas, k*pas + DUREE_BIP)
  unsigned long t = maintenant - debutSalve;
  int  k = t / pas;                                     // index du bip courant
  bool doitBiper = (k < NB_BIPS[niveau]) && ((t % pas) < DUREE_BIP);

  if (doitBiper && !bipOn) {
    M5.Speaker.tone(2400);                              // debut du bip
    bipOn = true;
  } else if (!doitBiper && bipOn) {
    M5.Speaker.mute();                               // fin du bip, sortie remise a 0
    bipOn = false;
  }
}
