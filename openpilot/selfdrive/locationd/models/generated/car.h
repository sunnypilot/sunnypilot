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
void car_err_fun(double *nom_x, double *delta_x, double *out_3911786354042064155);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5083852074412776924);
void car_H_mod_fun(double *state, double *out_8631509380512325248);
void car_f_fun(double *state, double dt, double *out_8422851872644073845);
void car_F_fun(double *state, double dt, double *out_3191485522034494131);
void car_h_25(double *state, double *unused, double *out_3829175281740838015);
void car_H_25(double *state, double *unused, double *out_4911542868012561528);
void car_h_24(double *state, double *unused, double *out_907842905137521494);
void car_H_24(double *state, double *unused, double *out_5382000350055900252);
void car_h_30(double *state, double *unused, double *out_3553981219456332126);
void car_H_30(double *state, double *unused, double *out_9007504875569381890);
void car_h_26(double *state, double *unused, double *out_8100519880621487711);
void car_H_26(double *state, double *unused, double *out_8653046186886617752);
void car_h_27(double *state, double *unused, double *out_8218527274554864455);
void car_H_27(double *state, double *unused, double *out_7215645126956226509);
void car_h_29(double *state, double *unused, double *out_1447692048204513519);
void car_H_29(double *state, double *unused, double *out_8929007853825777542);
void car_h_28(double *state, double *unused, double *out_187129545089362198);
void car_H_28(double *state, double *unused, double *out_6965377582260451291);
void car_h_31(double *state, double *unused, double *out_7466624809994860365);
void car_H_31(double *state, double *unused, double *out_4880896906135601100);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}