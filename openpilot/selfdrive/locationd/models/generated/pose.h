#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3567706058437479740);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5596409222382176605);
void pose_H_mod_fun(double *state, double *out_515640822301415464);
void pose_f_fun(double *state, double dt, double *out_7856279068596961620);
void pose_F_fun(double *state, double dt, double *out_5078499193012959605);
void pose_h_4(double *state, double *unused, double *out_393920892982647322);
void pose_H_4(double *state, double *unused, double *out_5668159207340496199);
void pose_h_10(double *state, double *unused, double *out_57922185167238945);
void pose_H_10(double *state, double *unused, double *out_6419819878476661173);
void pose_h_13(double *state, double *unused, double *out_5276078068076391756);
void pose_H_13(double *state, double *unused, double *out_1834403744037972175);
void pose_h_14(double *state, double *unused, double *out_3863487604829489094);
void pose_H_14(double *state, double *unused, double *out_2585370775045123903);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}