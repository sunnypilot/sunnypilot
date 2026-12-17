#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_1915738206961053947);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1815768501684042247);
void car_H_mod_fun(double *state, double *out_5587066768544471721);
void car_f_fun(double *state, double dt, double *out_8150369450083440771);
void car_F_fun(double *state, double dt, double *out_2670249177249306715);
void car_h_25(double *state, double *unused, double *out_1427266018117973645);
void car_H_25(double *state, double *unused, double *out_7955985479980415055);
void car_h_24(double *state, double *unused, double *out_5547574726026353358);
void car_H_24(double *state, double *unused, double *out_1380413673388896954);
void car_h_30(double *state, double *unused, double *out_1152071955833467756);
void car_H_30(double *state, double *unused, double *out_8085324427123655125);
void car_h_26(double *state, double *unused, double *out_6153745223494313401);
void car_H_26(double *state, double *unused, double *out_6749255274855080337);
void car_h_27(double *state, double *unused, double *out_3798641197717351302);
void car_H_27(double *state, double *unused, double *out_8186656334785471580);
void car_h_29(double *state, double *unused, double *out_7436090725971373652);
void car_H_29(double *state, double *unused, double *out_6473293607915920547);
void car_h_28(double *state, double *unused, double *out_2630897396641209565);
void car_H_28(double *state, double *unused, double *out_8436923879481246798);
void car_h_31(double *state, double *unused, double *out_5064715546371995995);
void car_H_31(double *state, double *unused, double *out_7925339518103454627);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}