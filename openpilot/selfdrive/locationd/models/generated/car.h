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
void car_err_fun(double *nom_x, double *delta_x, double *out_2130475307025503778);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4636456124112858645);
void car_H_mod_fun(double *state, double *out_4322069741890701861);
void car_f_fun(double *state, double dt, double *out_2262680886360235348);
void car_F_fun(double *state, double dt, double *out_1740093629327896020);
void car_h_25(double *state, double *unused, double *out_1857246078560287295);
void car_H_25(double *state, double *unused, double *out_842735403175873516);
void car_h_24(double *state, double *unused, double *out_7651906514971319293);
void car_H_24(double *state, double *unused, double *out_7043768083027034942);
void car_h_30(double *state, double *unused, double *out_8628081304910638231);
void car_H_30(double *state, double *unused, double *out_972074350319113586);
void car_h_26(double *state, double *unused, double *out_4673772705683265848);
void car_H_26(double *state, double *unused, double *out_4584238722049929740);
void car_h_27(double *state, double *unused, double *out_850663469688399873);
void car_H_27(double *state, double *unused, double *out_3146837662119538497);
void car_h_29(double *state, double *unused, double *out_5920171756661951063);
void car_H_29(double *state, double *unused, double *out_461843006004721402);
void car_h_28(double *state, double *unused, double *out_1453979354364877390);
void car_H_28(double *state, double *unused, double *out_1501787265560604849);
void car_h_31(double *state, double *unused, double *out_8012693274400947424);
void car_H_31(double *state, double *unused, double *out_812089441298913088);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}