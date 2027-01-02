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
void err_fun(double *nom_x, double *delta_x, double *out_4379172647059592193) {
   out_4379172647059592193[0] = delta_x[0] + nom_x[0];
   out_4379172647059592193[1] = delta_x[1] + nom_x[1];
   out_4379172647059592193[2] = delta_x[2] + nom_x[2];
   out_4379172647059592193[3] = delta_x[3] + nom_x[3];
   out_4379172647059592193[4] = delta_x[4] + nom_x[4];
   out_4379172647059592193[5] = delta_x[5] + nom_x[5];
   out_4379172647059592193[6] = delta_x[6] + nom_x[6];
   out_4379172647059592193[7] = delta_x[7] + nom_x[7];
   out_4379172647059592193[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5112595163688263994) {
   out_5112595163688263994[0] = -nom_x[0] + true_x[0];
   out_5112595163688263994[1] = -nom_x[1] + true_x[1];
   out_5112595163688263994[2] = -nom_x[2] + true_x[2];
   out_5112595163688263994[3] = -nom_x[3] + true_x[3];
   out_5112595163688263994[4] = -nom_x[4] + true_x[4];
   out_5112595163688263994[5] = -nom_x[5] + true_x[5];
   out_5112595163688263994[6] = -nom_x[6] + true_x[6];
   out_5112595163688263994[7] = -nom_x[7] + true_x[7];
   out_5112595163688263994[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3945485185543312941) {
   out_3945485185543312941[0] = 1.0;
   out_3945485185543312941[1] = 0.0;
   out_3945485185543312941[2] = 0.0;
   out_3945485185543312941[3] = 0.0;
   out_3945485185543312941[4] = 0.0;
   out_3945485185543312941[5] = 0.0;
   out_3945485185543312941[6] = 0.0;
   out_3945485185543312941[7] = 0.0;
   out_3945485185543312941[8] = 0.0;
   out_3945485185543312941[9] = 0.0;
   out_3945485185543312941[10] = 1.0;
   out_3945485185543312941[11] = 0.0;
   out_3945485185543312941[12] = 0.0;
   out_3945485185543312941[13] = 0.0;
   out_3945485185543312941[14] = 0.0;
   out_3945485185543312941[15] = 0.0;
   out_3945485185543312941[16] = 0.0;
   out_3945485185543312941[17] = 0.0;
   out_3945485185543312941[18] = 0.0;
   out_3945485185543312941[19] = 0.0;
   out_3945485185543312941[20] = 1.0;
   out_3945485185543312941[21] = 0.0;
   out_3945485185543312941[22] = 0.0;
   out_3945485185543312941[23] = 0.0;
   out_3945485185543312941[24] = 0.0;
   out_3945485185543312941[25] = 0.0;
   out_3945485185543312941[26] = 0.0;
   out_3945485185543312941[27] = 0.0;
   out_3945485185543312941[28] = 0.0;
   out_3945485185543312941[29] = 0.0;
   out_3945485185543312941[30] = 1.0;
   out_3945485185543312941[31] = 0.0;
   out_3945485185543312941[32] = 0.0;
   out_3945485185543312941[33] = 0.0;
   out_3945485185543312941[34] = 0.0;
   out_3945485185543312941[35] = 0.0;
   out_3945485185543312941[36] = 0.0;
   out_3945485185543312941[37] = 0.0;
   out_3945485185543312941[38] = 0.0;
   out_3945485185543312941[39] = 0.0;
   out_3945485185543312941[40] = 1.0;
   out_3945485185543312941[41] = 0.0;
   out_3945485185543312941[42] = 0.0;
   out_3945485185543312941[43] = 0.0;
   out_3945485185543312941[44] = 0.0;
   out_3945485185543312941[45] = 0.0;
   out_3945485185543312941[46] = 0.0;
   out_3945485185543312941[47] = 0.0;
   out_3945485185543312941[48] = 0.0;
   out_3945485185543312941[49] = 0.0;
   out_3945485185543312941[50] = 1.0;
   out_3945485185543312941[51] = 0.0;
   out_3945485185543312941[52] = 0.0;
   out_3945485185543312941[53] = 0.0;
   out_3945485185543312941[54] = 0.0;
   out_3945485185543312941[55] = 0.0;
   out_3945485185543312941[56] = 0.0;
   out_3945485185543312941[57] = 0.0;
   out_3945485185543312941[58] = 0.0;
   out_3945485185543312941[59] = 0.0;
   out_3945485185543312941[60] = 1.0;
   out_3945485185543312941[61] = 0.0;
   out_3945485185543312941[62] = 0.0;
   out_3945485185543312941[63] = 0.0;
   out_3945485185543312941[64] = 0.0;
   out_3945485185543312941[65] = 0.0;
   out_3945485185543312941[66] = 0.0;
   out_3945485185543312941[67] = 0.0;
   out_3945485185543312941[68] = 0.0;
   out_3945485185543312941[69] = 0.0;
   out_3945485185543312941[70] = 1.0;
   out_3945485185543312941[71] = 0.0;
   out_3945485185543312941[72] = 0.0;
   out_3945485185543312941[73] = 0.0;
   out_3945485185543312941[74] = 0.0;
   out_3945485185543312941[75] = 0.0;
   out_3945485185543312941[76] = 0.0;
   out_3945485185543312941[77] = 0.0;
   out_3945485185543312941[78] = 0.0;
   out_3945485185543312941[79] = 0.0;
   out_3945485185543312941[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6034647658568507911) {
   out_6034647658568507911[0] = state[0];
   out_6034647658568507911[1] = state[1];
   out_6034647658568507911[2] = state[2];
   out_6034647658568507911[3] = state[3];
   out_6034647658568507911[4] = state[4];
   out_6034647658568507911[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6034647658568507911[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6034647658568507911[7] = state[7];
   out_6034647658568507911[8] = state[8];
}
void F_fun(double *state, double dt, double *out_62860304143673586) {
   out_62860304143673586[0] = 1;
   out_62860304143673586[1] = 0;
   out_62860304143673586[2] = 0;
   out_62860304143673586[3] = 0;
   out_62860304143673586[4] = 0;
   out_62860304143673586[5] = 0;
   out_62860304143673586[6] = 0;
   out_62860304143673586[7] = 0;
   out_62860304143673586[8] = 0;
   out_62860304143673586[9] = 0;
   out_62860304143673586[10] = 1;
   out_62860304143673586[11] = 0;
   out_62860304143673586[12] = 0;
   out_62860304143673586[13] = 0;
   out_62860304143673586[14] = 0;
   out_62860304143673586[15] = 0;
   out_62860304143673586[16] = 0;
   out_62860304143673586[17] = 0;
   out_62860304143673586[18] = 0;
   out_62860304143673586[19] = 0;
   out_62860304143673586[20] = 1;
   out_62860304143673586[21] = 0;
   out_62860304143673586[22] = 0;
   out_62860304143673586[23] = 0;
   out_62860304143673586[24] = 0;
   out_62860304143673586[25] = 0;
   out_62860304143673586[26] = 0;
   out_62860304143673586[27] = 0;
   out_62860304143673586[28] = 0;
   out_62860304143673586[29] = 0;
   out_62860304143673586[30] = 1;
   out_62860304143673586[31] = 0;
   out_62860304143673586[32] = 0;
   out_62860304143673586[33] = 0;
   out_62860304143673586[34] = 0;
   out_62860304143673586[35] = 0;
   out_62860304143673586[36] = 0;
   out_62860304143673586[37] = 0;
   out_62860304143673586[38] = 0;
   out_62860304143673586[39] = 0;
   out_62860304143673586[40] = 1;
   out_62860304143673586[41] = 0;
   out_62860304143673586[42] = 0;
   out_62860304143673586[43] = 0;
   out_62860304143673586[44] = 0;
   out_62860304143673586[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_62860304143673586[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_62860304143673586[47] = -dt*stiffness_front*state[0]/state[1];
   out_62860304143673586[48] = -dt*stiffness_front*state[0]/state[1];
   out_62860304143673586[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_62860304143673586[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_62860304143673586[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_62860304143673586[52] = dt*stiffness_front*state[0]/state[1];
   out_62860304143673586[53] = -9.8100000000000005*dt;
   out_62860304143673586[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_62860304143673586[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_62860304143673586[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_62860304143673586[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_62860304143673586[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_62860304143673586[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_62860304143673586[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_62860304143673586[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_62860304143673586[62] = 0;
   out_62860304143673586[63] = 0;
   out_62860304143673586[64] = 0;
   out_62860304143673586[65] = 0;
   out_62860304143673586[66] = 0;
   out_62860304143673586[67] = 0;
   out_62860304143673586[68] = 0;
   out_62860304143673586[69] = 0;
   out_62860304143673586[70] = 1;
   out_62860304143673586[71] = 0;
   out_62860304143673586[72] = 0;
   out_62860304143673586[73] = 0;
   out_62860304143673586[74] = 0;
   out_62860304143673586[75] = 0;
   out_62860304143673586[76] = 0;
   out_62860304143673586[77] = 0;
   out_62860304143673586[78] = 0;
   out_62860304143673586[79] = 0;
   out_62860304143673586[80] = 1;
}
void h_25(double *state, double *unused, double *out_6240235418299816208) {
   out_6240235418299816208[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4820793929882315921) {
   out_4820793929882315921[0] = 0;
   out_4820793929882315921[1] = 0;
   out_4820793929882315921[2] = 0;
   out_4820793929882315921[3] = 0;
   out_4820793929882315921[4] = 0;
   out_4820793929882315921[5] = 0;
   out_4820793929882315921[6] = 1;
   out_4820793929882315921[7] = 0;
   out_4820793929882315921[8] = 0;
}
void h_24(double *state, double *unused, double *out_7954507793036380184) {
   out_7954507793036380184[0] = state[4];
   out_7954507793036380184[1] = state[5];
}
void H_24(double *state, double *unused, double *out_74284602915806887) {
   out_74284602915806887[0] = 0;
   out_74284602915806887[1] = 0;
   out_74284602915806887[2] = 0;
   out_74284602915806887[3] = 0;
   out_74284602915806887[4] = 1;
   out_74284602915806887[5] = 0;
   out_74284602915806887[6] = 0;
   out_74284602915806887[7] = 0;
   out_74284602915806887[8] = 0;
   out_74284602915806887[9] = 0;
   out_74284602915806887[10] = 0;
   out_74284602915806887[11] = 0;
   out_74284602915806887[12] = 0;
   out_74284602915806887[13] = 0;
   out_74284602915806887[14] = 1;
   out_74284602915806887[15] = 0;
   out_74284602915806887[16] = 0;
   out_74284602915806887[17] = 0;
}
void h_30(double *state, double *unused, double *out_6083048749948687063) {
   out_6083048749948687063[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7339126888389564548) {
   out_7339126888389564548[0] = 0;
   out_7339126888389564548[1] = 0;
   out_7339126888389564548[2] = 0;
   out_7339126888389564548[3] = 0;
   out_7339126888389564548[4] = 1;
   out_7339126888389564548[5] = 0;
   out_7339126888389564548[6] = 0;
   out_7339126888389564548[7] = 0;
   out_7339126888389564548[8] = 0;
}
void h_26(double *state, double *unused, double *out_7401315326079571321) {
   out_7401315326079571321[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1079290611008259697) {
   out_1079290611008259697[0] = 0;
   out_1079290611008259697[1] = 0;
   out_1079290611008259697[2] = 0;
   out_1079290611008259697[3] = 0;
   out_1079290611008259697[4] = 0;
   out_1079290611008259697[5] = 0;
   out_1079290611008259697[6] = 0;
   out_1079290611008259697[7] = 1;
   out_1079290611008259697[8] = 0;
}
void h_27(double *state, double *unused, double *out_7283307932146194577) {
   out_7283307932146194577[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8884023114136043851) {
   out_8884023114136043851[0] = 0;
   out_8884023114136043851[1] = 0;
   out_8884023114136043851[2] = 0;
   out_8884023114136043851[3] = 1;
   out_8884023114136043851[4] = 0;
   out_8884023114136043851[5] = 0;
   out_8884023114136043851[6] = 0;
   out_8884023114136043851[7] = 0;
   out_8884023114136043851[8] = 0;
}
void h_29(double *state, double *unused, double *out_695480005669899414) {
   out_695480005669899414[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7849358232703956732) {
   out_7849358232703956732[0] = 0;
   out_7849358232703956732[1] = 1;
   out_7849358232703956732[2] = 0;
   out_7849358232703956732[3] = 0;
   out_7849358232703956732[4] = 0;
   out_7849358232703956732[5] = 0;
   out_7849358232703956732[6] = 0;
   out_7849358232703956732[7] = 0;
   out_7849358232703956732[8] = 0;
}
void h_28(double *state, double *unused, double *out_2281634664485348932) {
   out_2281634664485348932[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2766959215634426158) {
   out_2766959215634426158[0] = 1;
   out_2766959215634426158[1] = 0;
   out_2766959215634426158[2] = 0;
   out_2766959215634426158[3] = 0;
   out_2766959215634426158[4] = 0;
   out_2766959215634426158[5] = 0;
   out_2766959215634426158[6] = 0;
   out_2766959215634426158[7] = 0;
   out_2766959215634426158[8] = 0;
}
void h_31(double *state, double *unused, double *out_4521715942986367781) {
   out_4521715942986367781[0] = state[8];
}
void H_31(double *state, double *unused, double *out_453082508774908221) {
   out_453082508774908221[0] = 0;
   out_453082508774908221[1] = 0;
   out_453082508774908221[2] = 0;
   out_453082508774908221[3] = 0;
   out_453082508774908221[4] = 0;
   out_453082508774908221[5] = 0;
   out_453082508774908221[6] = 0;
   out_453082508774908221[7] = 0;
   out_453082508774908221[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4379172647059592193) {
  err_fun(nom_x, delta_x, out_4379172647059592193);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5112595163688263994) {
  inv_err_fun(nom_x, true_x, out_5112595163688263994);
}
void car_H_mod_fun(double *state, double *out_3945485185543312941) {
  H_mod_fun(state, out_3945485185543312941);
}
void car_f_fun(double *state, double dt, double *out_6034647658568507911) {
  f_fun(state,  dt, out_6034647658568507911);
}
void car_F_fun(double *state, double dt, double *out_62860304143673586) {
  F_fun(state,  dt, out_62860304143673586);
}
void car_h_25(double *state, double *unused, double *out_6240235418299816208) {
  h_25(state, unused, out_6240235418299816208);
}
void car_H_25(double *state, double *unused, double *out_4820793929882315921) {
  H_25(state, unused, out_4820793929882315921);
}
void car_h_24(double *state, double *unused, double *out_7954507793036380184) {
  h_24(state, unused, out_7954507793036380184);
}
void car_H_24(double *state, double *unused, double *out_74284602915806887) {
  H_24(state, unused, out_74284602915806887);
}
void car_h_30(double *state, double *unused, double *out_6083048749948687063) {
  h_30(state, unused, out_6083048749948687063);
}
void car_H_30(double *state, double *unused, double *out_7339126888389564548) {
  H_30(state, unused, out_7339126888389564548);
}
void car_h_26(double *state, double *unused, double *out_7401315326079571321) {
  h_26(state, unused, out_7401315326079571321);
}
void car_H_26(double *state, double *unused, double *out_1079290611008259697) {
  H_26(state, unused, out_1079290611008259697);
}
void car_h_27(double *state, double *unused, double *out_7283307932146194577) {
  h_27(state, unused, out_7283307932146194577);
}
void car_H_27(double *state, double *unused, double *out_8884023114136043851) {
  H_27(state, unused, out_8884023114136043851);
}
void car_h_29(double *state, double *unused, double *out_695480005669899414) {
  h_29(state, unused, out_695480005669899414);
}
void car_H_29(double *state, double *unused, double *out_7849358232703956732) {
  H_29(state, unused, out_7849358232703956732);
}
void car_h_28(double *state, double *unused, double *out_2281634664485348932) {
  h_28(state, unused, out_2281634664485348932);
}
void car_H_28(double *state, double *unused, double *out_2766959215634426158) {
  H_28(state, unused, out_2766959215634426158);
}
void car_h_31(double *state, double *unused, double *out_4521715942986367781) {
  h_31(state, unused, out_4521715942986367781);
}
void car_H_31(double *state, double *unused, double *out_453082508774908221) {
  H_31(state, unused, out_453082508774908221);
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
