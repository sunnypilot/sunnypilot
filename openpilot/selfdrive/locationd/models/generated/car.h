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
void car_err_fun(double *nom_x, double *delta_x, double *out_5053737603988497086);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6899313056190984793);
void car_H_mod_fun(double *state, double *out_2425551914885080523);
void car_f_fun(double *state, double dt, double *out_3748903228908702267);
void car_F_fun(double *state, double dt, double *out_5757076204725527778);
void car_h_25(double *state, double *unused, double *out_6711800282138827816);
void car_H_25(double *state, double *unused, double *out_6828003932912233856);
void car_h_24(double *state, double *unused, double *out_616572384304587898);
void car_H_24(double *state, double *unused, double *out_2390674954728122535);
void car_h_30(double *state, double *unused, double *out_6762760396248854403);
void car_H_30(double *state, double *unused, double *out_2300307602784625658);
void car_h_26(double *state, double *unused, double *out_1761087128588008758);
void car_H_26(double *state, double *unused, double *out_3086500614038177632);
void car_h_27(double *state, double *unused, double *out_4107394961330130165);
void car_H_27(double *state, double *unused, double *out_4523901673968568875);
void car_h_29(double *state, double *unused, double *out_6458076461625372266);
void car_H_29(double *state, double *unused, double *out_2810538947099017842);
void car_h_28(double *state, double *unused, double *out_854985036351163067);
void car_H_28(double *state, double *unused, double *out_2271860069970512732);
void car_h_31(double *state, double *unused, double *out_6644753002315477659);
void car_H_31(double *state, double *unused, double *out_6858649894789194284);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}