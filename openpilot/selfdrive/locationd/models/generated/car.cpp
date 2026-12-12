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
void err_fun(double *nom_x, double *delta_x, double *out_1651670066070672123) {
   out_1651670066070672123[0] = delta_x[0] + nom_x[0];
   out_1651670066070672123[1] = delta_x[1] + nom_x[1];
   out_1651670066070672123[2] = delta_x[2] + nom_x[2];
   out_1651670066070672123[3] = delta_x[3] + nom_x[3];
   out_1651670066070672123[4] = delta_x[4] + nom_x[4];
   out_1651670066070672123[5] = delta_x[5] + nom_x[5];
   out_1651670066070672123[6] = delta_x[6] + nom_x[6];
   out_1651670066070672123[7] = delta_x[7] + nom_x[7];
   out_1651670066070672123[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4547965792339865895) {
   out_4547965792339865895[0] = -nom_x[0] + true_x[0];
   out_4547965792339865895[1] = -nom_x[1] + true_x[1];
   out_4547965792339865895[2] = -nom_x[2] + true_x[2];
   out_4547965792339865895[3] = -nom_x[3] + true_x[3];
   out_4547965792339865895[4] = -nom_x[4] + true_x[4];
   out_4547965792339865895[5] = -nom_x[5] + true_x[5];
   out_4547965792339865895[6] = -nom_x[6] + true_x[6];
   out_4547965792339865895[7] = -nom_x[7] + true_x[7];
   out_4547965792339865895[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7509312385313271777) {
   out_7509312385313271777[0] = 1.0;
   out_7509312385313271777[1] = 0.0;
   out_7509312385313271777[2] = 0.0;
   out_7509312385313271777[3] = 0.0;
   out_7509312385313271777[4] = 0.0;
   out_7509312385313271777[5] = 0.0;
   out_7509312385313271777[6] = 0.0;
   out_7509312385313271777[7] = 0.0;
   out_7509312385313271777[8] = 0.0;
   out_7509312385313271777[9] = 0.0;
   out_7509312385313271777[10] = 1.0;
   out_7509312385313271777[11] = 0.0;
   out_7509312385313271777[12] = 0.0;
   out_7509312385313271777[13] = 0.0;
   out_7509312385313271777[14] = 0.0;
   out_7509312385313271777[15] = 0.0;
   out_7509312385313271777[16] = 0.0;
   out_7509312385313271777[17] = 0.0;
   out_7509312385313271777[18] = 0.0;
   out_7509312385313271777[19] = 0.0;
   out_7509312385313271777[20] = 1.0;
   out_7509312385313271777[21] = 0.0;
   out_7509312385313271777[22] = 0.0;
   out_7509312385313271777[23] = 0.0;
   out_7509312385313271777[24] = 0.0;
   out_7509312385313271777[25] = 0.0;
   out_7509312385313271777[26] = 0.0;
   out_7509312385313271777[27] = 0.0;
   out_7509312385313271777[28] = 0.0;
   out_7509312385313271777[29] = 0.0;
   out_7509312385313271777[30] = 1.0;
   out_7509312385313271777[31] = 0.0;
   out_7509312385313271777[32] = 0.0;
   out_7509312385313271777[33] = 0.0;
   out_7509312385313271777[34] = 0.0;
   out_7509312385313271777[35] = 0.0;
   out_7509312385313271777[36] = 0.0;
   out_7509312385313271777[37] = 0.0;
   out_7509312385313271777[38] = 0.0;
   out_7509312385313271777[39] = 0.0;
   out_7509312385313271777[40] = 1.0;
   out_7509312385313271777[41] = 0.0;
   out_7509312385313271777[42] = 0.0;
   out_7509312385313271777[43] = 0.0;
   out_7509312385313271777[44] = 0.0;
   out_7509312385313271777[45] = 0.0;
   out_7509312385313271777[46] = 0.0;
   out_7509312385313271777[47] = 0.0;
   out_7509312385313271777[48] = 0.0;
   out_7509312385313271777[49] = 0.0;
   out_7509312385313271777[50] = 1.0;
   out_7509312385313271777[51] = 0.0;
   out_7509312385313271777[52] = 0.0;
   out_7509312385313271777[53] = 0.0;
   out_7509312385313271777[54] = 0.0;
   out_7509312385313271777[55] = 0.0;
   out_7509312385313271777[56] = 0.0;
   out_7509312385313271777[57] = 0.0;
   out_7509312385313271777[58] = 0.0;
   out_7509312385313271777[59] = 0.0;
   out_7509312385313271777[60] = 1.0;
   out_7509312385313271777[61] = 0.0;
   out_7509312385313271777[62] = 0.0;
   out_7509312385313271777[63] = 0.0;
   out_7509312385313271777[64] = 0.0;
   out_7509312385313271777[65] = 0.0;
   out_7509312385313271777[66] = 0.0;
   out_7509312385313271777[67] = 0.0;
   out_7509312385313271777[68] = 0.0;
   out_7509312385313271777[69] = 0.0;
   out_7509312385313271777[70] = 1.0;
   out_7509312385313271777[71] = 0.0;
   out_7509312385313271777[72] = 0.0;
   out_7509312385313271777[73] = 0.0;
   out_7509312385313271777[74] = 0.0;
   out_7509312385313271777[75] = 0.0;
   out_7509312385313271777[76] = 0.0;
   out_7509312385313271777[77] = 0.0;
   out_7509312385313271777[78] = 0.0;
   out_7509312385313271777[79] = 0.0;
   out_7509312385313271777[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2723723615884406627) {
   out_2723723615884406627[0] = state[0];
   out_2723723615884406627[1] = state[1];
   out_2723723615884406627[2] = state[2];
   out_2723723615884406627[3] = state[3];
   out_2723723615884406627[4] = state[4];
   out_2723723615884406627[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2723723615884406627[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2723723615884406627[7] = state[7];
   out_2723723615884406627[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6090548633467155935) {
   out_6090548633467155935[0] = 1;
   out_6090548633467155935[1] = 0;
   out_6090548633467155935[2] = 0;
   out_6090548633467155935[3] = 0;
   out_6090548633467155935[4] = 0;
   out_6090548633467155935[5] = 0;
   out_6090548633467155935[6] = 0;
   out_6090548633467155935[7] = 0;
   out_6090548633467155935[8] = 0;
   out_6090548633467155935[9] = 0;
   out_6090548633467155935[10] = 1;
   out_6090548633467155935[11] = 0;
   out_6090548633467155935[12] = 0;
   out_6090548633467155935[13] = 0;
   out_6090548633467155935[14] = 0;
   out_6090548633467155935[15] = 0;
   out_6090548633467155935[16] = 0;
   out_6090548633467155935[17] = 0;
   out_6090548633467155935[18] = 0;
   out_6090548633467155935[19] = 0;
   out_6090548633467155935[20] = 1;
   out_6090548633467155935[21] = 0;
   out_6090548633467155935[22] = 0;
   out_6090548633467155935[23] = 0;
   out_6090548633467155935[24] = 0;
   out_6090548633467155935[25] = 0;
   out_6090548633467155935[26] = 0;
   out_6090548633467155935[27] = 0;
   out_6090548633467155935[28] = 0;
   out_6090548633467155935[29] = 0;
   out_6090548633467155935[30] = 1;
   out_6090548633467155935[31] = 0;
   out_6090548633467155935[32] = 0;
   out_6090548633467155935[33] = 0;
   out_6090548633467155935[34] = 0;
   out_6090548633467155935[35] = 0;
   out_6090548633467155935[36] = 0;
   out_6090548633467155935[37] = 0;
   out_6090548633467155935[38] = 0;
   out_6090548633467155935[39] = 0;
   out_6090548633467155935[40] = 1;
   out_6090548633467155935[41] = 0;
   out_6090548633467155935[42] = 0;
   out_6090548633467155935[43] = 0;
   out_6090548633467155935[44] = 0;
   out_6090548633467155935[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6090548633467155935[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6090548633467155935[47] = -dt*stiffness_front*state[0]/state[1];
   out_6090548633467155935[48] = -dt*stiffness_front*state[0]/state[1];
   out_6090548633467155935[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6090548633467155935[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6090548633467155935[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6090548633467155935[52] = dt*stiffness_front*state[0]/state[1];
   out_6090548633467155935[53] = -9.8100000000000005*dt;
   out_6090548633467155935[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6090548633467155935[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6090548633467155935[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6090548633467155935[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6090548633467155935[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6090548633467155935[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6090548633467155935[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6090548633467155935[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6090548633467155935[62] = 0;
   out_6090548633467155935[63] = 0;
   out_6090548633467155935[64] = 0;
   out_6090548633467155935[65] = 0;
   out_6090548633467155935[66] = 0;
   out_6090548633467155935[67] = 0;
   out_6090548633467155935[68] = 0;
   out_6090548633467155935[69] = 0;
   out_6090548633467155935[70] = 1;
   out_6090548633467155935[71] = 0;
   out_6090548633467155935[72] = 0;
   out_6090548633467155935[73] = 0;
   out_6090548633467155935[74] = 0;
   out_6090548633467155935[75] = 0;
   out_6090548633467155935[76] = 0;
   out_6090548633467155935[77] = 0;
   out_6090548633467155935[78] = 0;
   out_6090548633467155935[79] = 0;
   out_6090548633467155935[80] = 1;
}
void h_25(double *state, double *unused, double *out_3573837409737030021) {
   out_3573837409737030021[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1744243462484042602) {
   out_1744243462484042602[0] = 0;
   out_1744243462484042602[1] = 0;
   out_1744243462484042602[2] = 0;
   out_1744243462484042602[3] = 0;
   out_1744243462484042602[4] = 0;
   out_1744243462484042602[5] = 0;
   out_1744243462484042602[6] = 1;
   out_1744243462484042602[7] = 0;
   out_1744243462484042602[8] = 0;
}
void h_24(double *state, double *unused, double *out_4553254335983247032) {
   out_4553254335983247032[0] = state[4];
   out_4553254335983247032[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8398448920592228359) {
   out_8398448920592228359[0] = 0;
   out_8398448920592228359[1] = 0;
   out_8398448920592228359[2] = 0;
   out_8398448920592228359[3] = 0;
   out_8398448920592228359[4] = 1;
   out_8398448920592228359[5] = 0;
   out_8398448920592228359[6] = 0;
   out_8398448920592228359[7] = 0;
   out_8398448920592228359[8] = 0;
   out_8398448920592228359[9] = 0;
   out_8398448920592228359[10] = 0;
   out_8398448920592228359[11] = 0;
   out_8398448920592228359[12] = 0;
   out_8398448920592228359[13] = 0;
   out_8398448920592228359[14] = 1;
   out_8398448920592228359[15] = 0;
   out_8398448920592228359[16] = 0;
   out_8398448920592228359[17] = 0;
}
void h_30(double *state, double *unused, double *out_4307435241017019164) {
   out_4307435241017019164[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2783452867643565596) {
   out_2783452867643565596[0] = 0;
   out_2783452867643565596[1] = 0;
   out_2783452867643565596[2] = 0;
   out_2783452867643565596[3] = 0;
   out_2783452867643565596[4] = 1;
   out_2783452867643565596[5] = 0;
   out_2783452867643565596[6] = 0;
   out_2783452867643565596[7] = 0;
   out_2783452867643565596[8] = 0;
}
void h_26(double *state, double *unused, double *out_694238026643826481) {
   out_694238026643826481[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1997259856390013622) {
   out_1997259856390013622[0] = 0;
   out_1997259856390013622[1] = 0;
   out_1997259856390013622[2] = 0;
   out_1997259856390013622[3] = 0;
   out_1997259856390013622[4] = 0;
   out_1997259856390013622[5] = 0;
   out_1997259856390013622[6] = 0;
   out_1997259856390013622[7] = 1;
   out_1997259856390013622[8] = 0;
}
void h_27(double *state, double *unused, double *out_3218405563894701758) {
   out_3218405563894701758[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4958216179443990507) {
   out_4958216179443990507[0] = 0;
   out_4958216179443990507[1] = 0;
   out_4958216179443990507[2] = 0;
   out_4958216179443990507[3] = 1;
   out_4958216179443990507[4] = 0;
   out_4958216179443990507[5] = 0;
   out_4958216179443990507[6] = 0;
   out_4958216179443990507[7] = 0;
   out_4958216179443990507[8] = 0;
}
void h_29(double *state, double *unused, double *out_7712957291828326671) {
   out_7712957291828326671[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2273221523329173412) {
   out_2273221523329173412[0] = 0;
   out_2273221523329173412[1] = 1;
   out_2273221523329173412[2] = 0;
   out_2273221523329173412[3] = 0;
   out_2273221523329173412[4] = 0;
   out_2273221523329173412[5] = 0;
   out_2273221523329173412[6] = 0;
   out_2273221523329173412[7] = 0;
   out_2273221523329173412[8] = 0;
}
void h_28(double *state, double *unused, double *out_8220078831555547403) {
   out_8220078831555547403[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7355620540398703986) {
   out_7355620540398703986[0] = 1;
   out_7355620540398703986[1] = 0;
   out_7355620540398703986[2] = 0;
   out_7355620540398703986[3] = 0;
   out_7355620540398703986[4] = 0;
   out_7355620540398703986[5] = 0;
   out_7355620540398703986[6] = 0;
   out_7355620540398703986[7] = 0;
   out_7355620540398703986[8] = 0;
}
void h_31(double *state, double *unused, double *out_1271403870376360368) {
   out_1271403870376360368[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2623467958623365098) {
   out_2623467958623365098[0] = 0;
   out_2623467958623365098[1] = 0;
   out_2623467958623365098[2] = 0;
   out_2623467958623365098[3] = 0;
   out_2623467958623365098[4] = 0;
   out_2623467958623365098[5] = 0;
   out_2623467958623365098[6] = 0;
   out_2623467958623365098[7] = 0;
   out_2623467958623365098[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1651670066070672123) {
  err_fun(nom_x, delta_x, out_1651670066070672123);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4547965792339865895) {
  inv_err_fun(nom_x, true_x, out_4547965792339865895);
}
void car_H_mod_fun(double *state, double *out_7509312385313271777) {
  H_mod_fun(state, out_7509312385313271777);
}
void car_f_fun(double *state, double dt, double *out_2723723615884406627) {
  f_fun(state,  dt, out_2723723615884406627);
}
void car_F_fun(double *state, double dt, double *out_6090548633467155935) {
  F_fun(state,  dt, out_6090548633467155935);
}
void car_h_25(double *state, double *unused, double *out_3573837409737030021) {
  h_25(state, unused, out_3573837409737030021);
}
void car_H_25(double *state, double *unused, double *out_1744243462484042602) {
  H_25(state, unused, out_1744243462484042602);
}
void car_h_24(double *state, double *unused, double *out_4553254335983247032) {
  h_24(state, unused, out_4553254335983247032);
}
void car_H_24(double *state, double *unused, double *out_8398448920592228359) {
  H_24(state, unused, out_8398448920592228359);
}
void car_h_30(double *state, double *unused, double *out_4307435241017019164) {
  h_30(state, unused, out_4307435241017019164);
}
void car_H_30(double *state, double *unused, double *out_2783452867643565596) {
  H_30(state, unused, out_2783452867643565596);
}
void car_h_26(double *state, double *unused, double *out_694238026643826481) {
  h_26(state, unused, out_694238026643826481);
}
void car_H_26(double *state, double *unused, double *out_1997259856390013622) {
  H_26(state, unused, out_1997259856390013622);
}
void car_h_27(double *state, double *unused, double *out_3218405563894701758) {
  h_27(state, unused, out_3218405563894701758);
}
void car_H_27(double *state, double *unused, double *out_4958216179443990507) {
  H_27(state, unused, out_4958216179443990507);
}
void car_h_29(double *state, double *unused, double *out_7712957291828326671) {
  h_29(state, unused, out_7712957291828326671);
}
void car_H_29(double *state, double *unused, double *out_2273221523329173412) {
  H_29(state, unused, out_2273221523329173412);
}
void car_h_28(double *state, double *unused, double *out_8220078831555547403) {
  h_28(state, unused, out_8220078831555547403);
}
void car_H_28(double *state, double *unused, double *out_7355620540398703986) {
  H_28(state, unused, out_7355620540398703986);
}
void car_h_31(double *state, double *unused, double *out_1271403870376360368) {
  h_31(state, unused, out_1271403870376360368);
}
void car_H_31(double *state, double *unused, double *out_2623467958623365098) {
  H_31(state, unused, out_2623467958623365098);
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
