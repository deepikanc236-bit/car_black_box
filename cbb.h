/* 
 * File:   cbb.h
 * Author: ELCOT
 *
 * Created on 3 December, 2026, 6:43 PM
 */

#ifndef CBB_H
#define	CBB_H
#define VIEW_LOG_SCREEN 1
#define DASHBOARD_SCREEN   0X01
#define PASSWORD_SCREEN    0X02
#define MENU_SCREEN        0X03
#define VIEW_LOG_SCREEN    0X04
void display_view_log(unsigned char log_no);
void display_time(void);
void display_dashboard(const char *event, unsigned char speed);

#endif	/* CBB_H */

