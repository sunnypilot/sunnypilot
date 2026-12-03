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
void car_err_fun(double *nom_x, double *delta_x, double *out_3320151325291654064);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_72833510668247370);
void car_H_mod_fun(double *state, double *out_3394334531591336849);
void car_f_fun(double *state, double dt, double *out_3570144551362009411);
void car_F_fun(double *state, double dt, double *out_7630318943039441180);
void car_h_25(double *state, double *unused, double *out_5635322587846147937);
void car_H_25(double *state, double *unused, double *out_8189165374519205958);
void car_h_24(double *state, double *unused, double *out_7940305620139466066);
void car_H_24(double *state, double *unused, double *out_8084929100184846092);
void car_h_30(double *state, double *unused, double *out_6040586259513052743);
void car_H_30(double *state, double *unused, double *out_5670832416011957331);
void car_h_26(double *state, double *unused, double *out_1038912991852207098);
void car_H_26(double *state, double *unused, double *out_6516075380316289434);
void car_h_27(double *state, double *unused, double *out_7407283234808898);
void car_H_27(double *state, double *unused, double *out_7845595727812382242);
void car_h_29(double *state, double *unused, double *out_3003800208068720058);
void car_H_29(double *state, double *unused, double *out_5160601071697565147);
void car_h_28(double *state, double *unused, double *out_8831125581517408559);
void car_H_28(double *state, double *unused, double *out_8203743984942455895);
void car_h_31(double *state, double *unused, double *out_3543634591797153580);
void car_H_31(double *state, double *unused, double *out_5889867278082937958);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}