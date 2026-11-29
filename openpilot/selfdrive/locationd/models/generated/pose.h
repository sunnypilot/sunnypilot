#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_563888458024996609);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2827031068694636390);
void pose_H_mod_fun(double *state, double *out_1263436547497383287);
void pose_f_fun(double *state, double dt, double *out_4109988172822782757);
void pose_F_fun(double *state, double dt, double *out_1638847560690775657);
void pose_h_4(double *state, double *unused, double *out_3140546782986528373);
void pose_H_4(double *state, double *unused, double *out_5665086132193337519);
void pose_h_10(double *state, double *unused, double *out_1047681176706420091);
void pose_H_10(double *state, double *unused, double *out_7033670843842498835);
void pose_h_13(double *state, double *unused, double *out_6433690639651374814);
void pose_H_13(double *state, double *unused, double *out_8877359957525670320);
void pose_h_14(double *state, double *unused, double *out_5481286407513675446);
void pose_H_14(double *state, double *unused, double *out_2582297699897965223);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}