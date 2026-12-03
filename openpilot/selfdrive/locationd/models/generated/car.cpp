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
void err_fun(double *nom_x, double *delta_x, double *out_6260459462328839733) {
   out_6260459462328839733[0] = delta_x[0] + nom_x[0];
   out_6260459462328839733[1] = delta_x[1] + nom_x[1];
   out_6260459462328839733[2] = delta_x[2] + nom_x[2];
   out_6260459462328839733[3] = delta_x[3] + nom_x[3];
   out_6260459462328839733[4] = delta_x[4] + nom_x[4];
   out_6260459462328839733[5] = delta_x[5] + nom_x[5];
   out_6260459462328839733[6] = delta_x[6] + nom_x[6];
   out_6260459462328839733[7] = delta_x[7] + nom_x[7];
   out_6260459462328839733[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7798149954911460365) {
   out_7798149954911460365[0] = -nom_x[0] + true_x[0];
   out_7798149954911460365[1] = -nom_x[1] + true_x[1];
   out_7798149954911460365[2] = -nom_x[2] + true_x[2];
   out_7798149954911460365[3] = -nom_x[3] + true_x[3];
   out_7798149954911460365[4] = -nom_x[4] + true_x[4];
   out_7798149954911460365[5] = -nom_x[5] + true_x[5];
   out_7798149954911460365[6] = -nom_x[6] + true_x[6];
   out_7798149954911460365[7] = -nom_x[7] + true_x[7];
   out_7798149954911460365[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2232983710753508558) {
   out_2232983710753508558[0] = 1.0;
   out_2232983710753508558[1] = 0.0;
   out_2232983710753508558[2] = 0.0;
   out_2232983710753508558[3] = 0.0;
   out_2232983710753508558[4] = 0.0;
   out_2232983710753508558[5] = 0.0;
   out_2232983710753508558[6] = 0.0;
   out_2232983710753508558[7] = 0.0;
   out_2232983710753508558[8] = 0.0;
   out_2232983710753508558[9] = 0.0;
   out_2232983710753508558[10] = 1.0;
   out_2232983710753508558[11] = 0.0;
   out_2232983710753508558[12] = 0.0;
   out_2232983710753508558[13] = 0.0;
   out_2232983710753508558[14] = 0.0;
   out_2232983710753508558[15] = 0.0;
   out_2232983710753508558[16] = 0.0;
   out_2232983710753508558[17] = 0.0;
   out_2232983710753508558[18] = 0.0;
   out_2232983710753508558[19] = 0.0;
   out_2232983710753508558[20] = 1.0;
   out_2232983710753508558[21] = 0.0;
   out_2232983710753508558[22] = 0.0;
   out_2232983710753508558[23] = 0.0;
   out_2232983710753508558[24] = 0.0;
   out_2232983710753508558[25] = 0.0;
   out_2232983710753508558[26] = 0.0;
   out_2232983710753508558[27] = 0.0;
   out_2232983710753508558[28] = 0.0;
   out_2232983710753508558[29] = 0.0;
   out_2232983710753508558[30] = 1.0;
   out_2232983710753508558[31] = 0.0;
   out_2232983710753508558[32] = 0.0;
   out_2232983710753508558[33] = 0.0;
   out_2232983710753508558[34] = 0.0;
   out_2232983710753508558[35] = 0.0;
   out_2232983710753508558[36] = 0.0;
   out_2232983710753508558[37] = 0.0;
   out_2232983710753508558[38] = 0.0;
   out_2232983710753508558[39] = 0.0;
   out_2232983710753508558[40] = 1.0;
   out_2232983710753508558[41] = 0.0;
   out_2232983710753508558[42] = 0.0;
   out_2232983710753508558[43] = 0.0;
   out_2232983710753508558[44] = 0.0;
   out_2232983710753508558[45] = 0.0;
   out_2232983710753508558[46] = 0.0;
   out_2232983710753508558[47] = 0.0;
   out_2232983710753508558[48] = 0.0;
   out_2232983710753508558[49] = 0.0;
   out_2232983710753508558[50] = 1.0;
   out_2232983710753508558[51] = 0.0;
   out_2232983710753508558[52] = 0.0;
   out_2232983710753508558[53] = 0.0;
   out_2232983710753508558[54] = 0.0;
   out_2232983710753508558[55] = 0.0;
   out_2232983710753508558[56] = 0.0;
   out_2232983710753508558[57] = 0.0;
   out_2232983710753508558[58] = 0.0;
   out_2232983710753508558[59] = 0.0;
   out_2232983710753508558[60] = 1.0;
   out_2232983710753508558[61] = 0.0;
   out_2232983710753508558[62] = 0.0;
   out_2232983710753508558[63] = 0.0;
   out_2232983710753508558[64] = 0.0;
   out_2232983710753508558[65] = 0.0;
   out_2232983710753508558[66] = 0.0;
   out_2232983710753508558[67] = 0.0;
   out_2232983710753508558[68] = 0.0;
   out_2232983710753508558[69] = 0.0;
   out_2232983710753508558[70] = 1.0;
   out_2232983710753508558[71] = 0.0;
   out_2232983710753508558[72] = 0.0;
   out_2232983710753508558[73] = 0.0;
   out_2232983710753508558[74] = 0.0;
   out_2232983710753508558[75] = 0.0;
   out_2232983710753508558[76] = 0.0;
   out_2232983710753508558[77] = 0.0;
   out_2232983710753508558[78] = 0.0;
   out_2232983710753508558[79] = 0.0;
   out_2232983710753508558[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6450959350259956477) {
   out_6450959350259956477[0] = state[0];
   out_6450959350259956477[1] = state[1];
   out_6450959350259956477[2] = state[2];
   out_6450959350259956477[3] = state[3];
   out_6450959350259956477[4] = state[4];
   out_6450959350259956477[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6450959350259956477[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6450959350259956477[7] = state[7];
   out_6450959350259956477[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2815838042347539124) {
   out_2815838042347539124[0] = 1;
   out_2815838042347539124[1] = 0;
   out_2815838042347539124[2] = 0;
   out_2815838042347539124[3] = 0;
   out_2815838042347539124[4] = 0;
   out_2815838042347539124[5] = 0;
   out_2815838042347539124[6] = 0;
   out_2815838042347539124[7] = 0;
   out_2815838042347539124[8] = 0;
   out_2815838042347539124[9] = 0;
   out_2815838042347539124[10] = 1;
   out_2815838042347539124[11] = 0;
   out_2815838042347539124[12] = 0;
   out_2815838042347539124[13] = 0;
   out_2815838042347539124[14] = 0;
   out_2815838042347539124[15] = 0;
   out_2815838042347539124[16] = 0;
   out_2815838042347539124[17] = 0;
   out_2815838042347539124[18] = 0;
   out_2815838042347539124[19] = 0;
   out_2815838042347539124[20] = 1;
   out_2815838042347539124[21] = 0;
   out_2815838042347539124[22] = 0;
   out_2815838042347539124[23] = 0;
   out_2815838042347539124[24] = 0;
   out_2815838042347539124[25] = 0;
   out_2815838042347539124[26] = 0;
   out_2815838042347539124[27] = 0;
   out_2815838042347539124[28] = 0;
   out_2815838042347539124[29] = 0;
   out_2815838042347539124[30] = 1;
   out_2815838042347539124[31] = 0;
   out_2815838042347539124[32] = 0;
   out_2815838042347539124[33] = 0;
   out_2815838042347539124[34] = 0;
   out_2815838042347539124[35] = 0;
   out_2815838042347539124[36] = 0;
   out_2815838042347539124[37] = 0;
   out_2815838042347539124[38] = 0;
   out_2815838042347539124[39] = 0;
   out_2815838042347539124[40] = 1;
   out_2815838042347539124[41] = 0;
   out_2815838042347539124[42] = 0;
   out_2815838042347539124[43] = 0;
   out_2815838042347539124[44] = 0;
   out_2815838042347539124[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2815838042347539124[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2815838042347539124[47] = -dt*stiffness_front*state[0]/state[1];
   out_2815838042347539124[48] = -dt*stiffness_front*state[0]/state[1];
   out_2815838042347539124[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2815838042347539124[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2815838042347539124[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2815838042347539124[52] = dt*stiffness_front*state[0]/state[1];
   out_2815838042347539124[53] = -9.8100000000000005*dt;
   out_2815838042347539124[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2815838042347539124[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2815838042347539124[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2815838042347539124[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2815838042347539124[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2815838042347539124[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2815838042347539124[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2815838042347539124[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2815838042347539124[62] = 0;
   out_2815838042347539124[63] = 0;
   out_2815838042347539124[64] = 0;
   out_2815838042347539124[65] = 0;
   out_2815838042347539124[66] = 0;
   out_2815838042347539124[67] = 0;
   out_2815838042347539124[68] = 0;
   out_2815838042347539124[69] = 0;
   out_2815838042347539124[70] = 1;
   out_2815838042347539124[71] = 0;
   out_2815838042347539124[72] = 0;
   out_2815838042347539124[73] = 0;
   out_2815838042347539124[74] = 0;
   out_2815838042347539124[75] = 0;
   out_2815838042347539124[76] = 0;
   out_2815838042347539124[77] = 0;
   out_2815838042347539124[78] = 0;
   out_2815838042347539124[79] = 0;
   out_2815838042347539124[80] = 1;
}
void h_25(double *state, double *unused, double *out_5943934556576628922) {
   out_5943934556576628922[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1290064927891856590) {
   out_1290064927891856590[0] = 0;
   out_1290064927891856590[1] = 0;
   out_1290064927891856590[2] = 0;
   out_1290064927891856590[3] = 0;
   out_1290064927891856590[4] = 0;
   out_1290064927891856590[5] = 0;
   out_1290064927891856590[6] = 1;
   out_1290064927891856590[7] = 0;
   out_1290064927891856590[8] = 0;
}
void h_24(double *state, double *unused, double *out_5090867961922235686) {
   out_5090867961922235686[0] = state[4];
   out_5090867961922235686[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2267860670910466546) {
   out_2267860670910466546[0] = 0;
   out_2267860670910466546[1] = 0;
   out_2267860670910466546[2] = 0;
   out_2267860670910466546[3] = 0;
   out_2267860670910466546[4] = 1;
   out_2267860670910466546[5] = 0;
   out_2267860670910466546[6] = 0;
   out_2267860670910466546[7] = 0;
   out_2267860670910466546[8] = 0;
   out_2267860670910466546[9] = 0;
   out_2267860670910466546[10] = 0;
   out_2267860670910466546[11] = 0;
   out_2267860670910466546[12] = 0;
   out_2267860670910466546[13] = 0;
   out_2267860670910466546[14] = 1;
   out_2267860670910466546[15] = 0;
   out_2267860670910466546[16] = 0;
   out_2267860670910466546[17] = 0;
}
void h_30(double *state, double *unused, double *out_4818016804709555067) {
   out_4818016804709555067[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5626625413599760165) {
   out_5626625413599760165[0] = 0;
   out_5626625413599760165[1] = 0;
   out_5626625413599760165[2] = 0;
   out_5626625413599760165[3] = 0;
   out_5626625413599760165[4] = 1;
   out_5626625413599760165[5] = 0;
   out_5626625413599760165[6] = 0;
   out_5626625413599760165[7] = 0;
   out_5626625413599760165[8] = 0;
}
void h_26(double *state, double *unused, double *out_183656462951290578) {
   out_183656462951290578[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5031568246765912814) {
   out_5031568246765912814[0] = 0;
   out_5031568246765912814[1] = 0;
   out_5031568246765912814[2] = 0;
   out_5031568246765912814[3] = 0;
   out_5031568246765912814[4] = 0;
   out_5031568246765912814[5] = 0;
   out_5031568246765912814[6] = 0;
   out_5031568246765912814[7] = 1;
   out_5031568246765912814[8] = 0;
}
void h_27(double *state, double *unused, double *out_2852374907689368218) {
   out_2852374907689368218[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3451862101799335254) {
   out_3451862101799335254[0] = 0;
   out_3451862101799335254[1] = 0;
   out_3451862101799335254[2] = 0;
   out_3451862101799335254[3] = 1;
   out_3451862101799335254[4] = 0;
   out_3451862101799335254[5] = 0;
   out_3451862101799335254[6] = 0;
   out_3451862101799335254[7] = 0;
   out_3451862101799335254[8] = 0;
}
void h_29(double *state, double *unused, double *out_667067226631277388) {
   out_667067226631277388[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1738499374929784221) {
   out_1738499374929784221[0] = 0;
   out_1738499374929784221[1] = 1;
   out_1738499374929784221[2] = 0;
   out_1738499374929784221[3] = 0;
   out_1738499374929784221[4] = 0;
   out_1738499374929784221[5] = 0;
   out_1738499374929784221[6] = 0;
   out_1738499374929784221[7] = 0;
   out_1738499374929784221[8] = 0;
}
void h_28(double *state, double *unused, double *out_7198086010874830531) {
   out_7198086010874830531[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3343899642139746353) {
   out_3343899642139746353[0] = 1;
   out_3343899642139746353[1] = 0;
   out_3343899642139746353[2] = 0;
   out_3343899642139746353[3] = 0;
   out_3343899642139746353[4] = 0;
   out_3343899642139746353[5] = 0;
   out_3343899642139746353[6] = 0;
   out_3343899642139746353[7] = 0;
   out_3343899642139746353[8] = 0;
}
void h_31(double *state, double *unused, double *out_6010981836399979079) {
   out_6010981836399979079[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1259418966014896162) {
   out_1259418966014896162[0] = 0;
   out_1259418966014896162[1] = 0;
   out_1259418966014896162[2] = 0;
   out_1259418966014896162[3] = 0;
   out_1259418966014896162[4] = 0;
   out_1259418966014896162[5] = 0;
   out_1259418966014896162[6] = 0;
   out_1259418966014896162[7] = 0;
   out_1259418966014896162[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6260459462328839733) {
  err_fun(nom_x, delta_x, out_6260459462328839733);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7798149954911460365) {
  inv_err_fun(nom_x, true_x, out_7798149954911460365);
}
void car_H_mod_fun(double *state, double *out_2232983710753508558) {
  H_mod_fun(state, out_2232983710753508558);
}
void car_f_fun(double *state, double dt, double *out_6450959350259956477) {
  f_fun(state,  dt, out_6450959350259956477);
}
void car_F_fun(double *state, double dt, double *out_2815838042347539124) {
  F_fun(state,  dt, out_2815838042347539124);
}
void car_h_25(double *state, double *unused, double *out_5943934556576628922) {
  h_25(state, unused, out_5943934556576628922);
}
void car_H_25(double *state, double *unused, double *out_1290064927891856590) {
  H_25(state, unused, out_1290064927891856590);
}
void car_h_24(double *state, double *unused, double *out_5090867961922235686) {
  h_24(state, unused, out_5090867961922235686);
}
void car_H_24(double *state, double *unused, double *out_2267860670910466546) {
  H_24(state, unused, out_2267860670910466546);
}
void car_h_30(double *state, double *unused, double *out_4818016804709555067) {
  h_30(state, unused, out_4818016804709555067);
}
void car_H_30(double *state, double *unused, double *out_5626625413599760165) {
  H_30(state, unused, out_5626625413599760165);
}
void car_h_26(double *state, double *unused, double *out_183656462951290578) {
  h_26(state, unused, out_183656462951290578);
}
void car_H_26(double *state, double *unused, double *out_5031568246765912814) {
  H_26(state, unused, out_5031568246765912814);
}
void car_h_27(double *state, double *unused, double *out_2852374907689368218) {
  h_27(state, unused, out_2852374907689368218);
}
void car_H_27(double *state, double *unused, double *out_3451862101799335254) {
  H_27(state, unused, out_3451862101799335254);
}
void car_h_29(double *state, double *unused, double *out_667067226631277388) {
  h_29(state, unused, out_667067226631277388);
}
void car_H_29(double *state, double *unused, double *out_1738499374929784221) {
  H_29(state, unused, out_1738499374929784221);
}
void car_h_28(double *state, double *unused, double *out_7198086010874830531) {
  h_28(state, unused, out_7198086010874830531);
}
void car_H_28(double *state, double *unused, double *out_3343899642139746353) {
  H_28(state, unused, out_3343899642139746353);
}
void car_h_31(double *state, double *unused, double *out_6010981836399979079) {
  h_31(state, unused, out_6010981836399979079);
}
void car_H_31(double *state, double *unused, double *out_1259418966014896162) {
  H_31(state, unused, out_1259418966014896162);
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
