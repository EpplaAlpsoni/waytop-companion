#ifndef UI_H
#define UI_H
struct overlay; struct player;
void ui_draw(struct overlay *, struct player *, int);
int ui_action(struct overlay *, int, int);
int ui_volume_hover(struct overlay *, int, int);
double ui_volume_value(struct overlay *, int);
void ui_round(struct overlay *);
#endif
