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
void car_err_fun(double *nom_x, double *delta_x, double *out_5761297224620115278);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8417861393122587897);
void car_H_mod_fun(double *state, double *out_654057561305791481);
void car_f_fun(double *state, double dt, double *out_2684224432343931176);
void car_F_fun(double *state, double dt, double *out_55750085971678647);
void car_h_25(double *state, double *unused, double *out_8423244857365624074);
void car_H_25(double *state, double *unused, double *out_2868923088683700196);
void car_h_24(double *state, double *unused, double *out_99847723384345678);
void car_H_24(double *state, double *unused, double *out_8159429351348924527);
void car_h_30(double *state, double *unused, double *out_8698438919650129963);
void car_H_30(double *state, double *unused, double *out_8661130643534234665);
void car_h_26(double *state, double *unused, double *out_7143899833250724002);
void car_H_26(double *state, double *unused, double *out_872580230190356028);
void car_h_27(double *state, double *unused, double *out_7255501056289482337);
void car_H_27(double *state, double *unused, double *out_7610850118374892040);
void car_h_29(double *state, double *unused, double *out_5661652868205797278);
void car_H_29(double *state, double *unused, double *out_8150899299219842481);
void car_h_28(double *state, double *unused, double *out_8083050889140439156);
void car_H_28(double *state, double *unused, double *out_5213445757420178561);
void car_h_31(double *state, double *unused, double *out_5475518867010139113);
void car_H_31(double *state, double *unused, double *out_2899569050560660624);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}