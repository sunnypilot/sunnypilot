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
void car_err_fun(double *nom_x, double *delta_x, double *out_2111248365578988423);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7094079730301204247);
void car_H_mod_fun(double *state, double *out_4188113604629444660);
void car_f_fun(double *state, double dt, double *out_9191422028397862659);
void car_F_fun(double *state, double dt, double *out_3163730143474970705);
void car_h_25(double *state, double *unused, double *out_528145520964278048);
void car_H_25(double *state, double *unused, double *out_5065442243167869719);
void car_h_24(double *state, double *unused, double *out_103988344712301953);
void car_H_24(double *state, double *unused, double *out_6753258679036973910);
void car_h_30(double *state, double *unused, double *out_7353127129789771137);
void car_H_30(double *state, double *unused, double *out_7583775201675118346);
void car_h_26(double *state, double *unused, double *out_8296636982691433572);
void car_H_26(double *state, double *unused, double *out_1323938924293813495);
void car_h_27(double *state, double *unused, double *out_75170363712199469);
void car_H_27(double *state, double *unused, double *out_5409011889874693435);
void car_h_29(double *state, double *unused, double *out_350364425996705358);
void car_H_29(double *state, double *unused, double *out_8094006545989510530);
void car_h_28(double *state, double *unused, double *out_5076843631373045114);
void car_H_28(double *state, double *unused, double *out_3011607528919979956);
void car_h_31(double *state, double *unused, double *out_3475871511319763009);
void car_H_31(double *state, double *unused, double *out_697730822060462019);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}