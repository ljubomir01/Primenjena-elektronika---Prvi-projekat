#ifndef CONFIG_H
#define CONFIG_H
/* ================= ADC KANALI ================= */

/*#define GAS_ADC_CHANNEL      8   // AN0 - MQ-3
#define LIGHT_ADC_CHANNEL    9   // AN1 - Fotootpornik
#define TOUCH_X_CHANNEL      2   // AN2 - Touch X
#define TOUCH_Y_CHANNEL      3   // AN3 - Touch Y*/

/* ================= PRAGOVI ================= */

#define GAS_THRESHOLD        1500   // Prag za gas
#define LIGHT_THRESHOLD      2000   // Informativno (dan/noc)

/* ================= TOUCH ZONE GRANICE ================= */
/* (empirijski odredjene vrednosti) */

/*#define TOUCH_DOOR_X_MIN          90
#define TOUCH_DOOR_X_MAX          130

#define TOUCH_DOOR_Y_MIN         60
#define TOUCH_DOOR_Y_MAX         70*/

#define TOUCH_ALARM_Y_MIN     40
#define TOUCH_ALARM_Y_MAX     50

#define TOUCH_ALARM_X_MIN    40
#define TOUCH_ALARM_X_MAX    90



#endif
