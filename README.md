# Programmation embarquée en C – Bare Metal (STM32F103RB)

Projet personnel d’apprentissage de la programmation embarquée en C bare metal sur microcontrôleur STM32F103RB, sans HAL ni librairie d’abstraction.

L’objectif est de comprendre en profondeur le fonctionnement du microcontrôleur en manipulant directement les registres matériels (GPIO, RCC, TIM, NVIC, etc.).

Pour ce faire, je vais me baser sur le cours [OpenClassrooms : "Développez en C pour l'embarqué"](https://openclassrooms.com/fr/courses/4117396-developpez-en-c-pour-l-embarque)  

## 🎯 Objectifs

- Comprendre l’architecture d’un microcontrôleur ARM Cortex-M3
- Manipuler les registres mémoire (RCC, GPIO, TIM, EXTI, NVIC…)
- Configurer et utiliser :
- - GPIO en entrée / sortie
- - Timers (mode polling et interruption)
- - Interruption matérielle
- - PWM

## 🛠 Environnement de développement
- Carte : [STM32 NUCLEO-F103RB](https://www.st.com/en/evaluation-tools/nucleo-f103rb.html)  
- MCU : STM32F103RB (ARM Cortex-M3)
- IDE : [Eclipse IDE for Embedded C/C++](https://www.eclipse.org/downloads/packages/release/2025-12/r/eclipse-ide-embedded-cc-developers)
- Documentation utilisée :
- - Reference Manual STM32F103 (RM008)
- - Datasheet STM32F103RB
- - User Manual Nucleo-F103RB

La carte Nucleo-F103RB permet de limiter le câblage externe dans un premier temps, grâce a 2 de ses composants intégrés :
- Bouton utilisateur B1 → PC13
- LED LD2 → PA5

NUCLEO-F103RB : 

![STM32F103RB](NUCLEO-F103RB.png)

Pinout :
![pinout](nucleo_f103rb_pinout.png)

---

## 📂 Projets réalisés

### 🔹 P3-3 : Lecture d’entrée et contrôle LED
#### Objectif :
Détecter l’appui sur le bouton B1 via le registre GPIOx_IDR et changer l’état de la LED LD2.

#### Compétences travaillées :
- Activation d’horloge GPIO (RCC)
- Configuration GPIO en entrée et sortie
- Lecture du registre IDR
- Manipulation du registre ODR
- Logique de polling

---

### 🔹 P3-4 : Introduction aux Timers
#### Objectif :
- Comprendre le fonctionnement des timers matériels
- Configurer un timer
- Utiliser le polling sur le flag d’update pour toggler la LED

#### Compétences travaillées :
- Configuration du prescaler (PSC)
- Configuration de l’auto-reload register (ARR)
- Gestion du flag UIF
- Notion de base de temps matérielle

---

### 🔹 P3-5 : Interruption Timer (TIM2)
#### Objectif :
Déclencher une interruption périodique via TIM2 et toggler la LED dans le handler d’interruption.

#### Compétences travaillées :
- Configuration du NVIC
- Activation des interruptions TIM
- Écriture d’un handler d’interruption
- Séparation logique main / ISR
- Notion de temps réel

---

### 🔹 P3-6 : Mini-jeu avec Machine à États
#### Description
1. La LED reste éteinte pendant une durée aléatoire bornée.
2. Elle s’allume pendant 200 ms.
3. Si l’utilisateur appuie sur le bouton pendant ce délai la LED LD2 clignote 3 fois.

#### Contraintes techniques
- Utilisation d’un seul timer
- Timer en mode interruption
- Scrutation du bouton
- Gestion du temps via machine à états

---

### 🔹 PWM – Modulation de Largeur d’Impulsion
#### Objectif :
Configurer un timer en mode PWM pour faire varier l’intensité lumineuse d’une LED (PA6).

#### Compétences travaillées :
- Configuration timer en mode PWM
- Utilisation du registre CCR
- Compréhension du rapport cyclique (Duty Cycle)
- Notions de signal périodique et fréquence
