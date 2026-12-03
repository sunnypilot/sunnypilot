#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2801247145689855202);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8569396437409459699);
void pose_H_mod_fun(double *state, double *out_3175201544431517920);
void pose_f_fun(double *state, double dt, double *out_3137715466953901023);
void pose_F_fun(double *state, double dt, double *out_6832078600439762264);
void pose_h_4(double *state, double *unused, double *out_2635444198400900204);
void pose_H_4(double *state, double *unused, double *out_4373149026314416024);
void pose_h_10(double *state, double *unused, double *out_435554812519032968);
void pose_H_10(double *state, double *unused, double *out_4773197802551565504);
void pose_h_13(double *state, double *unused, double *out_2783357447860910290);
void pose_H_13(double *state, double *unused, double *out_7585422851646748825);
void pose_h_14(double *state, double *unused, double *out_6002180163831293807);
void pose_H_14(double *state, double *unused, double *out_1290360594019043728);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}