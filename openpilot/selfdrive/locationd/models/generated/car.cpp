#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6086342599727376519) {
   out_6086342599727376519[0] = delta_x[0] + nom_x[0];
   out_6086342599727376519[1] = delta_x[1] + nom_x[1];
   out_6086342599727376519[2] = delta_x[2] + nom_x[2];
   out_6086342599727376519[3] = delta_x[3] + nom_x[3];
   out_6086342599727376519[4] = delta_x[4] + nom_x[4];
   out_6086342599727376519[5] = delta_x[5] + nom_x[5];
   out_6086342599727376519[6] = delta_x[6] + nom_x[6];
   out_6086342599727376519[7] = delta_x[7] + nom_x[7];
   out_6086342599727376519[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8934686007067315247) {
   out_8934686007067315247[0] = -nom_x[0] + true_x[0];
   out_8934686007067315247[1] = -nom_x[1] + true_x[1];
   out_8934686007067315247[2] = -nom_x[2] + true_x[2];
   out_8934686007067315247[3] = -nom_x[3] + true_x[3];
   out_8934686007067315247[4] = -nom_x[4] + true_x[4];
   out_8934686007067315247[5] = -nom_x[5] + true_x[5];
   out_8934686007067315247[6] = -nom_x[6] + true_x[6];
   out_8934686007067315247[7] = -nom_x[7] + true_x[7];
   out_8934686007067315247[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_9035730523416305373) {
   out_9035730523416305373[0] = 1.0;
   out_9035730523416305373[1] = 0.0;
   out_9035730523416305373[2] = 0.0;
   out_9035730523416305373[3] = 0.0;
   out_9035730523416305373[4] = 0.0;
   out_9035730523416305373[5] = 0.0;
   out_9035730523416305373[6] = 0.0;
   out_9035730523416305373[7] = 0.0;
   out_9035730523416305373[8] = 0.0;
   out_9035730523416305373[9] = 0.0;
   out_9035730523416305373[10] = 1.0;
   out_9035730523416305373[11] = 0.0;
   out_9035730523416305373[12] = 0.0;
   out_9035730523416305373[13] = 0.0;
   out_9035730523416305373[14] = 0.0;
   out_9035730523416305373[15] = 0.0;
   out_9035730523416305373[16] = 0.0;
   out_9035730523416305373[17] = 0.0;
   out_9035730523416305373[18] = 0.0;
   out_9035730523416305373[19] = 0.0;
   out_9035730523416305373[20] = 1.0;
   out_9035730523416305373[21] = 0.0;
   out_9035730523416305373[22] = 0.0;
   out_9035730523416305373[23] = 0.0;
   out_9035730523416305373[24] = 0.0;
   out_9035730523416305373[25] = 0.0;
   out_9035730523416305373[26] = 0.0;
   out_9035730523416305373[27] = 0.0;
   out_9035730523416305373[28] = 0.0;
   out_9035730523416305373[29] = 0.0;
   out_9035730523416305373[30] = 1.0;
   out_9035730523416305373[31] = 0.0;
   out_9035730523416305373[32] = 0.0;
   out_9035730523416305373[33] = 0.0;
   out_9035730523416305373[34] = 0.0;
   out_9035730523416305373[35] = 0.0;
   out_9035730523416305373[36] = 0.0;
   out_9035730523416305373[37] = 0.0;
   out_9035730523416305373[38] = 0.0;
   out_9035730523416305373[39] = 0.0;
   out_9035730523416305373[40] = 1.0;
   out_9035730523416305373[41] = 0.0;
   out_9035730523416305373[42] = 0.0;
   out_9035730523416305373[43] = 0.0;
   out_9035730523416305373[44] = 0.0;
   out_9035730523416305373[45] = 0.0;
   out_9035730523416305373[46] = 0.0;
   out_9035730523416305373[47] = 0.0;
   out_9035730523416305373[48] = 0.0;
   out_9035730523416305373[49] = 0.0;
   out_9035730523416305373[50] = 1.0;
   out_9035730523416305373[51] = 0.0;
   out_9035730523416305373[52] = 0.0;
   out_9035730523416305373[53] = 0.0;
   out_9035730523416305373[54] = 0.0;
   out_9035730523416305373[55] = 0.0;
   out_9035730523416305373[56] = 0.0;
   out_9035730523416305373[57] = 0.0;
   out_9035730523416305373[58] = 0.0;
   out_9035730523416305373[59] = 0.0;
   out_9035730523416305373[60] = 1.0;
   out_9035730523416305373[61] = 0.0;
   out_9035730523416305373[62] = 0.0;
   out_9035730523416305373[63] = 0.0;
   out_9035730523416305373[64] = 0.0;
   out_9035730523416305373[65] = 0.0;
   out_9035730523416305373[66] = 0.0;
   out_9035730523416305373[67] = 0.0;
   out_9035730523416305373[68] = 0.0;
   out_9035730523416305373[69] = 0.0;
   out_9035730523416305373[70] = 1.0;
   out_9035730523416305373[71] = 0.0;
   out_9035730523416305373[72] = 0.0;
   out_9035730523416305373[73] = 0.0;
   out_9035730523416305373[74] = 0.0;
   out_9035730523416305373[75] = 0.0;
   out_9035730523416305373[76] = 0.0;
   out_9035730523416305373[77] = 0.0;
   out_9035730523416305373[78] = 0.0;
   out_9035730523416305373[79] = 0.0;
   out_9035730523416305373[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_884568293573803875) {
   out_884568293573803875[0] = state[0];
   out_884568293573803875[1] = state[1];
   out_884568293573803875[2] = state[2];
   out_884568293573803875[3] = state[3];
   out_884568293573803875[4] = state[4];
   out_884568293573803875[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_884568293573803875[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_884568293573803875[7] = state[7];
   out_884568293573803875[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1877906599021273150) {
   out_1877906599021273150[0] = 1;
   out_1877906599021273150[1] = 0;
   out_1877906599021273150[2] = 0;
   out_1877906599021273150[3] = 0;
   out_1877906599021273150[4] = 0;
   out_1877906599021273150[5] = 0;
   out_1877906599021273150[6] = 0;
   out_1877906599021273150[7] = 0;
   out_1877906599021273150[8] = 0;
   out_1877906599021273150[9] = 0;
   out_1877906599021273150[10] = 1;
   out_1877906599021273150[11] = 0;
   out_1877906599021273150[12] = 0;
   out_1877906599021273150[13] = 0;
   out_1877906599021273150[14] = 0;
   out_1877906599021273150[15] = 0;
   out_1877906599021273150[16] = 0;
   out_1877906599021273150[17] = 0;
   out_1877906599021273150[18] = 0;
   out_1877906599021273150[19] = 0;
   out_1877906599021273150[20] = 1;
   out_1877906599021273150[21] = 0;
   out_1877906599021273150[22] = 0;
   out_1877906599021273150[23] = 0;
   out_1877906599021273150[24] = 0;
   out_1877906599021273150[25] = 0;
   out_1877906599021273150[26] = 0;
   out_1877906599021273150[27] = 0;
   out_1877906599021273150[28] = 0;
   out_1877906599021273150[29] = 0;
   out_1877906599021273150[30] = 1;
   out_1877906599021273150[31] = 0;
   out_1877906599021273150[32] = 0;
   out_1877906599021273150[33] = 0;
   out_1877906599021273150[34] = 0;
   out_1877906599021273150[35] = 0;
   out_1877906599021273150[36] = 0;
   out_1877906599021273150[37] = 0;
   out_1877906599021273150[38] = 0;
   out_1877906599021273150[39] = 0;
   out_1877906599021273150[40] = 1;
   out_1877906599021273150[41] = 0;
   out_1877906599021273150[42] = 0;
   out_1877906599021273150[43] = 0;
   out_1877906599021273150[44] = 0;
   out_1877906599021273150[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1877906599021273150[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1877906599021273150[47] = -dt*stiffness_front*state[0]/state[1];
   out_1877906599021273150[48] = -dt*stiffness_front*state[0]/state[1];
   out_1877906599021273150[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1877906599021273150[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1877906599021273150[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1877906599021273150[52] = dt*stiffness_front*state[0]/state[1];
   out_1877906599021273150[53] = -9.8100000000000005*dt;
   out_1877906599021273150[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1877906599021273150[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1877906599021273150[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1877906599021273150[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1877906599021273150[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1877906599021273150[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1877906599021273150[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1877906599021273150[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1877906599021273150[62] = 0;
   out_1877906599021273150[63] = 0;
   out_1877906599021273150[64] = 0;
   out_1877906599021273150[65] = 0;
   out_1877906599021273150[66] = 0;
   out_1877906599021273150[67] = 0;
   out_1877906599021273150[68] = 0;
   out_1877906599021273150[69] = 0;
   out_1877906599021273150[70] = 1;
   out_1877906599021273150[71] = 0;
   out_1877906599021273150[72] = 0;
   out_1877906599021273150[73] = 0;
   out_1877906599021273150[74] = 0;
   out_1877906599021273150[75] = 0;
   out_1877906599021273150[76] = 0;
   out_1877906599021273150[77] = 0;
   out_1877906599021273150[78] = 0;
   out_1877906599021273150[79] = 0;
   out_1877906599021273150[80] = 1;
}
void h_25(double *state, double *unused, double *out_251167457987996475) {
   out_251167457987996475[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1114392490442445568) {
   out_1114392490442445568[0] = 0;
   out_1114392490442445568[1] = 0;
   out_1114392490442445568[2] = 0;
   out_1114392490442445568[3] = 0;
   out_1114392490442445568[4] = 0;
   out_1114392490442445568[5] = 0;
   out_1114392490442445568[6] = 1;
   out_1114392490442445568[7] = 0;
   out_1114392490442445568[8] = 0;
}
void h_24(double *state, double *unused, double *out_8127165888818111207) {
   out_8127165888818111207[0] = state[4];
   out_8127165888818111207[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4528684002585500028) {
   out_4528684002585500028[0] = 0;
   out_4528684002585500028[1] = 0;
   out_4528684002585500028[2] = 0;
   out_4528684002585500028[3] = 0;
   out_4528684002585500028[4] = 1;
   out_4528684002585500028[5] = 0;
   out_4528684002585500028[6] = 0;
   out_4528684002585500028[7] = 0;
   out_4528684002585500028[8] = 0;
   out_4528684002585500028[9] = 0;
   out_4528684002585500028[10] = 0;
   out_4528684002585500028[11] = 0;
   out_4528684002585500028[12] = 0;
   out_4528684002585500028[13] = 0;
   out_4528684002585500028[14] = 1;
   out_4528684002585500028[15] = 0;
   out_4528684002585500028[16] = 0;
   out_4528684002585500028[17] = 0;
}
void h_30(double *state, double *unused, double *out_8144106952872519834) {
   out_8144106952872519834[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5642088820570053766) {
   out_5642088820570053766[0] = 0;
   out_5642088820570053766[1] = 0;
   out_5642088820570053766[2] = 0;
   out_5642088820570053766[3] = 0;
   out_5642088820570053766[4] = 1;
   out_5642088820570053766[5] = 0;
   out_5642088820570053766[6] = 0;
   out_5642088820570053766[7] = 0;
   out_5642088820570053766[8] = 0;
}
void h_26(double *state, double *unused, double *out_5331554849602666451) {
   out_5331554849602666451[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4855895809316501792) {
   out_4855895809316501792[0] = 0;
   out_4855895809316501792[1] = 0;
   out_4855895809316501792[2] = 0;
   out_4855895809316501792[3] = 0;
   out_4855895809316501792[4] = 0;
   out_4855895809316501792[5] = 0;
   out_4855895809316501792[6] = 0;
   out_4855895809316501792[7] = 1;
   out_4855895809316501792[8] = 0;
}
void h_27(double *state, double *unused, double *out_4750505809672849170) {
   out_4750505809672849170[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7816852132370478677) {
   out_7816852132370478677[0] = 0;
   out_7816852132370478677[1] = 0;
   out_7816852132370478677[2] = 0;
   out_7816852132370478677[3] = 1;
   out_7816852132370478677[4] = 0;
   out_7816852132370478677[5] = 0;
   out_7816852132370478677[6] = 0;
   out_7816852132370478677[7] = 0;
   out_7816852132370478677[8] = 0;
}
void h_29(double *state, double *unused, double *out_3299874417043966003) {
   out_3299874417043966003[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5131857476255661582) {
   out_5131857476255661582[0] = 0;
   out_5131857476255661582[1] = 1;
   out_5131857476255661582[2] = 0;
   out_5131857476255661582[3] = 0;
   out_5131857476255661582[4] = 0;
   out_5131857476255661582[5] = 0;
   out_5131857476255661582[6] = 0;
   out_5131857476255661582[7] = 0;
   out_5131857476255661582[8] = 0;
}
void h_28(double *state, double *unused, double *out_4231463362333991595) {
   out_4231463362333991595[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3168227204690335331) {
   out_3168227204690335331[0] = 1;
   out_3168227204690335331[1] = 0;
   out_3168227204690335331[2] = 0;
   out_3168227204690335331[3] = 0;
   out_3168227204690335331[4] = 0;
   out_3168227204690335331[5] = 0;
   out_3168227204690335331[6] = 0;
   out_3168227204690335331[7] = 0;
   out_3168227204690335331[8] = 0;
}
void h_31(double *state, double *unused, double *out_526361520272502364) {
   out_526361520272502364[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5482103911549853268) {
   out_5482103911549853268[0] = 0;
   out_5482103911549853268[1] = 0;
   out_5482103911549853268[2] = 0;
   out_5482103911549853268[3] = 0;
   out_5482103911549853268[4] = 0;
   out_5482103911549853268[5] = 0;
   out_5482103911549853268[6] = 0;
   out_5482103911549853268[7] = 0;
   out_5482103911549853268[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6086342599727376519) {
  err_fun(nom_x, delta_x, out_6086342599727376519);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8934686007067315247) {
  inv_err_fun(nom_x, true_x, out_8934686007067315247);
}
void car_H_mod_fun(double *state, double *out_9035730523416305373) {
  H_mod_fun(state, out_9035730523416305373);
}
void car_f_fun(double *state, double dt, double *out_884568293573803875) {
  f_fun(state,  dt, out_884568293573803875);
}
void car_F_fun(double *state, double dt, double *out_1877906599021273150) {
  F_fun(state,  dt, out_1877906599021273150);
}
void car_h_25(double *state, double *unused, double *out_251167457987996475) {
  h_25(state, unused, out_251167457987996475);
}
void car_H_25(double *state, double *unused, double *out_1114392490442445568) {
  H_25(state, unused, out_1114392490442445568);
}
void car_h_24(double *state, double *unused, double *out_8127165888818111207) {
  h_24(state, unused, out_8127165888818111207);
}
void car_H_24(double *state, double *unused, double *out_4528684002585500028) {
  H_24(state, unused, out_4528684002585500028);
}
void car_h_30(double *state, double *unused, double *out_8144106952872519834) {
  h_30(state, unused, out_8144106952872519834);
}
void car_H_30(double *state, double *unused, double *out_5642088820570053766) {
  H_30(state, unused, out_5642088820570053766);
}
void car_h_26(double *state, double *unused, double *out_5331554849602666451) {
  h_26(state, unused, out_5331554849602666451);
}
void car_H_26(double *state, double *unused, double *out_4855895809316501792) {
  H_26(state, unused, out_4855895809316501792);
}
void car_h_27(double *state, double *unused, double *out_4750505809672849170) {
  h_27(state, unused, out_4750505809672849170);
}
void car_H_27(double *state, double *unused, double *out_7816852132370478677) {
  H_27(state, unused, out_7816852132370478677);
}
void car_h_29(double *state, double *unused, double *out_3299874417043966003) {
  h_29(state, unused, out_3299874417043966003);
}
void car_H_29(double *state, double *unused, double *out_5131857476255661582) {
  H_29(state, unused, out_5131857476255661582);
}
void car_h_28(double *state, double *unused, double *out_4231463362333991595) {
  h_28(state, unused, out_4231463362333991595);
}
void car_H_28(double *state, double *unused, double *out_3168227204690335331) {
  H_28(state, unused, out_3168227204690335331);
}
void car_h_31(double *state, double *unused, double *out_526361520272502364) {
  h_31(state, unused, out_526361520272502364);
}
void car_H_31(double *state, double *unused, double *out_5482103911549853268) {
  H_31(state, unused, out_5482103911549853268);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
