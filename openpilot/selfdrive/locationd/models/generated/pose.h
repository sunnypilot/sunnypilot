#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8168416739606895803);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3057897882863967962);
void pose_H_mod_fun(double *state, double *out_6594382606130563608);
void pose_f_fun(double *state, double dt, double *out_6504340226095737101);
void pose_F_fun(double *state, double dt, double *out_4607914382712738234);
void pose_h_4(double *state, double *unused, double *out_2137612360266360217);
void pose_H_4(double *state, double *unused, double *out_6699843082539907273);
void pose_h_10(double *state, double *unused, double *out_7016754519570762378);
void pose_H_10(double *state, double *unused, double *out_8316913381183877230);
void pose_h_13(double *state, double *unused, double *out_4613864469397978140);
void pose_H_13(double *state, double *unused, double *out_3487569257207574472);
void pose_h_14(double *state, double *unused, double *out_760770090126629913);
void pose_H_14(double *state, double *unused, double *out_2736602226200422744);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}