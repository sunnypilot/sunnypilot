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
void err_fun(double *nom_x, double *delta_x, double *out_883530734696462340) {
   out_883530734696462340[0] = delta_x[0] + nom_x[0];
   out_883530734696462340[1] = delta_x[1] + nom_x[1];
   out_883530734696462340[2] = delta_x[2] + nom_x[2];
   out_883530734696462340[3] = delta_x[3] + nom_x[3];
   out_883530734696462340[4] = delta_x[4] + nom_x[4];
   out_883530734696462340[5] = delta_x[5] + nom_x[5];
   out_883530734696462340[6] = delta_x[6] + nom_x[6];
   out_883530734696462340[7] = delta_x[7] + nom_x[7];
   out_883530734696462340[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3654347083426950345) {
   out_3654347083426950345[0] = -nom_x[0] + true_x[0];
   out_3654347083426950345[1] = -nom_x[1] + true_x[1];
   out_3654347083426950345[2] = -nom_x[2] + true_x[2];
   out_3654347083426950345[3] = -nom_x[3] + true_x[3];
   out_3654347083426950345[4] = -nom_x[4] + true_x[4];
   out_3654347083426950345[5] = -nom_x[5] + true_x[5];
   out_3654347083426950345[6] = -nom_x[6] + true_x[6];
   out_3654347083426950345[7] = -nom_x[7] + true_x[7];
   out_3654347083426950345[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1597022200765930999) {
   out_1597022200765930999[0] = 1.0;
   out_1597022200765930999[1] = 0.0;
   out_1597022200765930999[2] = 0.0;
   out_1597022200765930999[3] = 0.0;
   out_1597022200765930999[4] = 0.0;
   out_1597022200765930999[5] = 0.0;
   out_1597022200765930999[6] = 0.0;
   out_1597022200765930999[7] = 0.0;
   out_1597022200765930999[8] = 0.0;
   out_1597022200765930999[9] = 0.0;
   out_1597022200765930999[10] = 1.0;
   out_1597022200765930999[11] = 0.0;
   out_1597022200765930999[12] = 0.0;
   out_1597022200765930999[13] = 0.0;
   out_1597022200765930999[14] = 0.0;
   out_1597022200765930999[15] = 0.0;
   out_1597022200765930999[16] = 0.0;
   out_1597022200765930999[17] = 0.0;
   out_1597022200765930999[18] = 0.0;
   out_1597022200765930999[19] = 0.0;
   out_1597022200765930999[20] = 1.0;
   out_1597022200765930999[21] = 0.0;
   out_1597022200765930999[22] = 0.0;
   out_1597022200765930999[23] = 0.0;
   out_1597022200765930999[24] = 0.0;
   out_1597022200765930999[25] = 0.0;
   out_1597022200765930999[26] = 0.0;
   out_1597022200765930999[27] = 0.0;
   out_1597022200765930999[28] = 0.0;
   out_1597022200765930999[29] = 0.0;
   out_1597022200765930999[30] = 1.0;
   out_1597022200765930999[31] = 0.0;
   out_1597022200765930999[32] = 0.0;
   out_1597022200765930999[33] = 0.0;
   out_1597022200765930999[34] = 0.0;
   out_1597022200765930999[35] = 0.0;
   out_1597022200765930999[36] = 0.0;
   out_1597022200765930999[37] = 0.0;
   out_1597022200765930999[38] = 0.0;
   out_1597022200765930999[39] = 0.0;
   out_1597022200765930999[40] = 1.0;
   out_1597022200765930999[41] = 0.0;
   out_1597022200765930999[42] = 0.0;
   out_1597022200765930999[43] = 0.0;
   out_1597022200765930999[44] = 0.0;
   out_1597022200765930999[45] = 0.0;
   out_1597022200765930999[46] = 0.0;
   out_1597022200765930999[47] = 0.0;
   out_1597022200765930999[48] = 0.0;
   out_1597022200765930999[49] = 0.0;
   out_1597022200765930999[50] = 1.0;
   out_1597022200765930999[51] = 0.0;
   out_1597022200765930999[52] = 0.0;
   out_1597022200765930999[53] = 0.0;
   out_1597022200765930999[54] = 0.0;
   out_1597022200765930999[55] = 0.0;
   out_1597022200765930999[56] = 0.0;
   out_1597022200765930999[57] = 0.0;
   out_1597022200765930999[58] = 0.0;
   out_1597022200765930999[59] = 0.0;
   out_1597022200765930999[60] = 1.0;
   out_1597022200765930999[61] = 0.0;
   out_1597022200765930999[62] = 0.0;
   out_1597022200765930999[63] = 0.0;
   out_1597022200765930999[64] = 0.0;
   out_1597022200765930999[65] = 0.0;
   out_1597022200765930999[66] = 0.0;
   out_1597022200765930999[67] = 0.0;
   out_1597022200765930999[68] = 0.0;
   out_1597022200765930999[69] = 0.0;
   out_1597022200765930999[70] = 1.0;
   out_1597022200765930999[71] = 0.0;
   out_1597022200765930999[72] = 0.0;
   out_1597022200765930999[73] = 0.0;
   out_1597022200765930999[74] = 0.0;
   out_1597022200765930999[75] = 0.0;
   out_1597022200765930999[76] = 0.0;
   out_1597022200765930999[77] = 0.0;
   out_1597022200765930999[78] = 0.0;
   out_1597022200765930999[79] = 0.0;
   out_1597022200765930999[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7800809327099433404) {
   out_7800809327099433404[0] = state[0];
   out_7800809327099433404[1] = state[1];
   out_7800809327099433404[2] = state[2];
   out_7800809327099433404[3] = state[3];
   out_7800809327099433404[4] = state[4];
   out_7800809327099433404[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7800809327099433404[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7800809327099433404[7] = state[7];
   out_7800809327099433404[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2583560781588437962) {
   out_2583560781588437962[0] = 1;
   out_2583560781588437962[1] = 0;
   out_2583560781588437962[2] = 0;
   out_2583560781588437962[3] = 0;
   out_2583560781588437962[4] = 0;
   out_2583560781588437962[5] = 0;
   out_2583560781588437962[6] = 0;
   out_2583560781588437962[7] = 0;
   out_2583560781588437962[8] = 0;
   out_2583560781588437962[9] = 0;
   out_2583560781588437962[10] = 1;
   out_2583560781588437962[11] = 0;
   out_2583560781588437962[12] = 0;
   out_2583560781588437962[13] = 0;
   out_2583560781588437962[14] = 0;
   out_2583560781588437962[15] = 0;
   out_2583560781588437962[16] = 0;
   out_2583560781588437962[17] = 0;
   out_2583560781588437962[18] = 0;
   out_2583560781588437962[19] = 0;
   out_2583560781588437962[20] = 1;
   out_2583560781588437962[21] = 0;
   out_2583560781588437962[22] = 0;
   out_2583560781588437962[23] = 0;
   out_2583560781588437962[24] = 0;
   out_2583560781588437962[25] = 0;
   out_2583560781588437962[26] = 0;
   out_2583560781588437962[27] = 0;
   out_2583560781588437962[28] = 0;
   out_2583560781588437962[29] = 0;
   out_2583560781588437962[30] = 1;
   out_2583560781588437962[31] = 0;
   out_2583560781588437962[32] = 0;
   out_2583560781588437962[33] = 0;
   out_2583560781588437962[34] = 0;
   out_2583560781588437962[35] = 0;
   out_2583560781588437962[36] = 0;
   out_2583560781588437962[37] = 0;
   out_2583560781588437962[38] = 0;
   out_2583560781588437962[39] = 0;
   out_2583560781588437962[40] = 1;
   out_2583560781588437962[41] = 0;
   out_2583560781588437962[42] = 0;
   out_2583560781588437962[43] = 0;
   out_2583560781588437962[44] = 0;
   out_2583560781588437962[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2583560781588437962[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2583560781588437962[47] = -dt*stiffness_front*state[0]/state[1];
   out_2583560781588437962[48] = -dt*stiffness_front*state[0]/state[1];
   out_2583560781588437962[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2583560781588437962[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2583560781588437962[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2583560781588437962[52] = dt*stiffness_front*state[0]/state[1];
   out_2583560781588437962[53] = -9.8100000000000005*dt;
   out_2583560781588437962[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2583560781588437962[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2583560781588437962[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2583560781588437962[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2583560781588437962[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2583560781588437962[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2583560781588437962[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2583560781588437962[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2583560781588437962[62] = 0;
   out_2583560781588437962[63] = 0;
   out_2583560781588437962[64] = 0;
   out_2583560781588437962[65] = 0;
   out_2583560781588437962[66] = 0;
   out_2583560781588437962[67] = 0;
   out_2583560781588437962[68] = 0;
   out_2583560781588437962[69] = 0;
   out_2583560781588437962[70] = 1;
   out_2583560781588437962[71] = 0;
   out_2583560781588437962[72] = 0;
   out_2583560781588437962[73] = 0;
   out_2583560781588437962[74] = 0;
   out_2583560781588437962[75] = 0;
   out_2583560781588437962[76] = 0;
   out_2583560781588437962[77] = 0;
   out_2583560781588437962[78] = 0;
   out_2583560781588437962[79] = 0;
   out_2583560781588437962[80] = 1;
}
void h_25(double *state, double *unused, double *out_4049714543616646871) {
   out_4049714543616646871[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3197808642161938110) {
   out_3197808642161938110[0] = 0;
   out_3197808642161938110[1] = 0;
   out_3197808642161938110[2] = 0;
   out_3197808642161938110[3] = 0;
   out_3197808642161938110[4] = 0;
   out_3197808642161938110[5] = 0;
   out_3197808642161938110[6] = 1;
   out_3197808642161938110[7] = 0;
   out_3197808642161938110[8] = 0;
}
void h_24(double *state, double *unused, double *out_1200678361700931556) {
   out_1200678361700931556[0] = state[4];
   out_1200678361700931556[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5370458241167437676) {
   out_5370458241167437676[0] = 0;
   out_5370458241167437676[1] = 0;
   out_5370458241167437676[2] = 0;
   out_5370458241167437676[3] = 0;
   out_5370458241167437676[4] = 1;
   out_5370458241167437676[5] = 0;
   out_5370458241167437676[6] = 0;
   out_5370458241167437676[7] = 0;
   out_5370458241167437676[8] = 0;
   out_5370458241167437676[9] = 0;
   out_5370458241167437676[10] = 0;
   out_5370458241167437676[11] = 0;
   out_5370458241167437676[12] = 0;
   out_5370458241167437676[13] = 0;
   out_5370458241167437676[14] = 1;
   out_5370458241167437676[15] = 0;
   out_5370458241167437676[16] = 0;
   out_5370458241167437676[17] = 0;
}
void h_30(double *state, double *unused, double *out_2599083150987763704) {
   out_2599083150987763704[0] = state[4];
}
void H_30(double *state, double *unused, double *out_679475683654689483) {
   out_679475683654689483[0] = 0;
   out_679475683654689483[1] = 0;
   out_679475683654689483[2] = 0;
   out_679475683654689483[3] = 0;
   out_679475683654689483[4] = 1;
   out_679475683654689483[5] = 0;
   out_679475683654689483[6] = 0;
   out_679475683654689483[7] = 0;
   out_679475683654689483[8] = 0;
}
void h_26(double *state, double *unused, double *out_6015356440636833720) {
   out_6015356440636833720[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6939311961035994334) {
   out_6939311961035994334[0] = 0;
   out_6939311961035994334[1] = 0;
   out_6939311961035994334[2] = 0;
   out_6939311961035994334[3] = 0;
   out_6939311961035994334[4] = 0;
   out_6939311961035994334[5] = 0;
   out_6939311961035994334[6] = 0;
   out_6939311961035994334[7] = 1;
   out_6939311961035994334[8] = 0;
}
void h_27(double *state, double *unused, double *out_1012928492172314186) {
   out_1012928492172314186[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8546475789619580397) {
   out_8546475789619580397[0] = 0;
   out_8546475789619580397[1] = 0;
   out_8546475789619580397[2] = 0;
   out_8546475789619580397[3] = 1;
   out_8546475789619580397[4] = 0;
   out_8546475789619580397[5] = 0;
   out_8546475789619580397[6] = 0;
   out_8546475789619580397[7] = 0;
   out_8546475789619580397[8] = 0;
}
void h_29(double *state, double *unused, double *out_7600756418648609349) {
   out_7600756418648609349[0] = state[1];
}
void H_29(double *state, double *unused, double *out_169244339340297299) {
   out_169244339340297299[0] = 0;
   out_169244339340297299[1] = 1;
   out_169244339340297299[2] = 0;
   out_169244339340297299[3] = 0;
   out_169244339340297299[4] = 0;
   out_169244339340297299[5] = 0;
   out_169244339340297299[6] = 0;
   out_169244339340297299[7] = 0;
   out_169244339340297299[8] = 0;
}
void h_28(double *state, double *unused, double *out_6014601759833159831) {
   out_6014601759833159831[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5251643356409827873) {
   out_5251643356409827873[0] = 1;
   out_5251643356409827873[1] = 0;
   out_5251643356409827873[2] = 0;
   out_5251643356409827873[3] = 0;
   out_5251643356409827873[4] = 0;
   out_5251643356409827873[5] = 0;
   out_5251643356409827873[6] = 0;
   out_5251643356409827873[7] = 0;
   out_5251643356409827873[8] = 0;
}
void h_31(double *state, double *unused, double *out_3774520481332140982) {
   out_3774520481332140982[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7565520063269345810) {
   out_7565520063269345810[0] = 0;
   out_7565520063269345810[1] = 0;
   out_7565520063269345810[2] = 0;
   out_7565520063269345810[3] = 0;
   out_7565520063269345810[4] = 0;
   out_7565520063269345810[5] = 0;
   out_7565520063269345810[6] = 0;
   out_7565520063269345810[7] = 0;
   out_7565520063269345810[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_883530734696462340) {
  err_fun(nom_x, delta_x, out_883530734696462340);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3654347083426950345) {
  inv_err_fun(nom_x, true_x, out_3654347083426950345);
}
void car_H_mod_fun(double *state, double *out_1597022200765930999) {
  H_mod_fun(state, out_1597022200765930999);
}
void car_f_fun(double *state, double dt, double *out_7800809327099433404) {
  f_fun(state,  dt, out_7800809327099433404);
}
void car_F_fun(double *state, double dt, double *out_2583560781588437962) {
  F_fun(state,  dt, out_2583560781588437962);
}
void car_h_25(double *state, double *unused, double *out_4049714543616646871) {
  h_25(state, unused, out_4049714543616646871);
}
void car_H_25(double *state, double *unused, double *out_3197808642161938110) {
  H_25(state, unused, out_3197808642161938110);
}
void car_h_24(double *state, double *unused, double *out_1200678361700931556) {
  h_24(state, unused, out_1200678361700931556);
}
void car_H_24(double *state, double *unused, double *out_5370458241167437676) {
  H_24(state, unused, out_5370458241167437676);
}
void car_h_30(double *state, double *unused, double *out_2599083150987763704) {
  h_30(state, unused, out_2599083150987763704);
}
void car_H_30(double *state, double *unused, double *out_679475683654689483) {
  H_30(state, unused, out_679475683654689483);
}
void car_h_26(double *state, double *unused, double *out_6015356440636833720) {
  h_26(state, unused, out_6015356440636833720);
}
void car_H_26(double *state, double *unused, double *out_6939311961035994334) {
  H_26(state, unused, out_6939311961035994334);
}
void car_h_27(double *state, double *unused, double *out_1012928492172314186) {
  h_27(state, unused, out_1012928492172314186);
}
void car_H_27(double *state, double *unused, double *out_8546475789619580397) {
  H_27(state, unused, out_8546475789619580397);
}
void car_h_29(double *state, double *unused, double *out_7600756418648609349) {
  h_29(state, unused, out_7600756418648609349);
}
void car_H_29(double *state, double *unused, double *out_169244339340297299) {
  H_29(state, unused, out_169244339340297299);
}
void car_h_28(double *state, double *unused, double *out_6014601759833159831) {
  h_28(state, unused, out_6014601759833159831);
}
void car_H_28(double *state, double *unused, double *out_5251643356409827873) {
  H_28(state, unused, out_5251643356409827873);
}
void car_h_31(double *state, double *unused, double *out_3774520481332140982) {
  h_31(state, unused, out_3774520481332140982);
}
void car_H_31(double *state, double *unused, double *out_7565520063269345810) {
  H_31(state, unused, out_7565520063269345810);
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
