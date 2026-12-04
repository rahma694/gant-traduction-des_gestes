# Gant de traduction de la langue des signes

Gant instrumenté qui traduit des postures de la main en messages. Chaque doigt porte un capteur de flexion lu par un ESP32 ; une centrale inertielle (IMU) donne l'orientation de la main et sert de condition d'activation.

## Principe

1. **Capteur** : la résistance du capteur de flexion change quand le doigt se plie.
2. **Conditionnement** : un pont diviseur de tension la convertit en tension.
3. **Conversion** : l'ADC de l'ESP32 la transforme en valeur numérique (0 à 4095).
4. **Décision** : la valeur est comparée à un seuil calibré au démarrage (hystérésis et anti-rebond pour éviter les faux déclenchements).
5. **IMU (MPU6050)** : l'accéléromètre mesure l'inclinaison de la main. Main au repos, les doigts sont ignorés ; main levée ou baissée, ils sont pris en compte.
6. **Sortie** : le message associé au doigt plié et à l'orientation s'affiche sur le port série.

## Matériel

- ESP32
- 5 capteurs de flexion (un par doigt) avec résistances de rappel (pont diviseur)
- IMU MPU6050 (I2C : SDA = GPIO 21, SCL = GPIO 22)

## Branchements (à adapter à ton montage)

| Élément | Broche ESP32 |
|---|---|
| Pouce | GPIO 36 |
| Index | GPIO 39 |
| Majeur | GPIO 34 |
| Annulaire | GPIO 35 |
| Auriculaire | GPIO 32 |
| MPU6050 SDA / SCL | GPIO 21 / GPIO 22 |

## Utilisation

1. Installer les bibliothèques Arduino **Adafruit MPU6050** et **Adafruit Unified Sensor**.
2. Ouvrir `gant_imu/gant_imu.ino` dans l'IDE Arduino, choisir la carte ESP32 et téléverser.
3. Ouvrir le moniteur série à 115200 bauds.
4. Au démarrage, ouvrir et fermer la main pendant 6 secondes : le programme mesure le minimum et le maximum de chaque doigt et place les seuils.
5. Plier un doigt, main levée ou baissée : le message s'affiche.

## Statut du projet

Mettre à jour cette liste avec l'état réel :

- [ ] Lecture des 5 capteurs de flexion et calibration des seuils
- [ ] Anti-rebond et hystérésis
- [ ] Intégration de l'IMU comme condition d'activation
- [ ] Tests chiffrés (nombre de messages corrects sur N essais)

## Limites connues

- Postures statiques uniquement : les gestes en mouvement ne sont pas reconnus.
- Calibration à refaire pour chaque utilisateur.
- L'accéléromètre seul donne l'inclinaison, pas la rotation de la main.

## Pistes d'amélioration

- Exploiter le gyroscope de l'IMU pour les gestes dynamiques.
- Entraîner un modèle d'apprentissage sur des gestes enregistrés pour reconnaître plus de signes.
- Envoi des messages par Bluetooth vers un téléphone.

## Auteure

Rahma El Yousfi, élève ingénieure en mécatronique, ENISO.
