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
void err_fun(double *nom_x, double *delta_x, double *out_2111248365578988423) {
   out_2111248365578988423[0] = delta_x[0] + nom_x[0];
   out_2111248365578988423[1] = delta_x[1] + nom_x[1];
   out_2111248365578988423[2] = delta_x[2] + nom_x[2];
   out_2111248365578988423[3] = delta_x[3] + nom_x[3];
   out_2111248365578988423[4] = delta_x[4] + nom_x[4];
   out_2111248365578988423[5] = delta_x[5] + nom_x[5];
   out_2111248365578988423[6] = delta_x[6] + nom_x[6];
   out_2111248365578988423[7] = delta_x[7] + nom_x[7];
   out_2111248365578988423[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7094079730301204247) {
   out_7094079730301204247[0] = -nom_x[0] + true_x[0];
   out_7094079730301204247[1] = -nom_x[1] + true_x[1];
   out_7094079730301204247[2] = -nom_x[2] + true_x[2];
   out_7094079730301204247[3] = -nom_x[3] + true_x[3];
   out_7094079730301204247[4] = -nom_x[4] + true_x[4];
   out_7094079730301204247[5] = -nom_x[5] + true_x[5];
   out_7094079730301204247[6] = -nom_x[6] + true_x[6];
   out_7094079730301204247[7] = -nom_x[7] + true_x[7];
   out_7094079730301204247[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4188113604629444660) {
   out_4188113604629444660[0] = 1.0;
   out_4188113604629444660[1] = 0.0;
   out_4188113604629444660[2] = 0.0;
   out_4188113604629444660[3] = 0.0;
   out_4188113604629444660[4] = 0.0;
   out_4188113604629444660[5] = 0.0;
   out_4188113604629444660[6] = 0.0;
   out_4188113604629444660[7] = 0.0;
   out_4188113604629444660[8] = 0.0;
   out_4188113604629444660[9] = 0.0;
   out_4188113604629444660[10] = 1.0;
   out_4188113604629444660[11] = 0.0;
   out_4188113604629444660[12] = 0.0;
   out_4188113604629444660[13] = 0.0;
   out_4188113604629444660[14] = 0.0;
   out_4188113604629444660[15] = 0.0;
   out_4188113604629444660[16] = 0.0;
   out_4188113604629444660[17] = 0.0;
   out_4188113604629444660[18] = 0.0;
   out_4188113604629444660[19] = 0.0;
   out_4188113604629444660[20] = 1.0;
   out_4188113604629444660[21] = 0.0;
   out_4188113604629444660[22] = 0.0;
   out_4188113604629444660[23] = 0.0;
   out_4188113604629444660[24] = 0.0;
   out_4188113604629444660[25] = 0.0;
   out_4188113604629444660[26] = 0.0;
   out_4188113604629444660[27] = 0.0;
   out_4188113604629444660[28] = 0.0;
   out_4188113604629444660[29] = 0.0;
   out_4188113604629444660[30] = 1.0;
   out_4188113604629444660[31] = 0.0;
   out_4188113604629444660[32] = 0.0;
   out_4188113604629444660[33] = 0.0;
   out_4188113604629444660[34] = 0.0;
   out_4188113604629444660[35] = 0.0;
   out_4188113604629444660[36] = 0.0;
   out_4188113604629444660[37] = 0.0;
   out_4188113604629444660[38] = 0.0;
   out_4188113604629444660[39] = 0.0;
   out_4188113604629444660[40] = 1.0;
   out_4188113604629444660[41] = 0.0;
   out_4188113604629444660[42] = 0.0;
   out_4188113604629444660[43] = 0.0;
   out_4188113604629444660[44] = 0.0;
   out_4188113604629444660[45] = 0.0;
   out_4188113604629444660[46] = 0.0;
   out_4188113604629444660[47] = 0.0;
   out_4188113604629444660[48] = 0.0;
   out_4188113604629444660[49] = 0.0;
   out_4188113604629444660[50] = 1.0;
   out_4188113604629444660[51] = 0.0;
   out_4188113604629444660[52] = 0.0;
   out_4188113604629444660[53] = 0.0;
   out_4188113604629444660[54] = 0.0;
   out_4188113604629444660[55] = 0.0;
   out_4188113604629444660[56] = 0.0;
   out_4188113604629444660[57] = 0.0;
   out_4188113604629444660[58] = 0.0;
   out_4188113604629444660[59] = 0.0;
   out_4188113604629444660[60] = 1.0;
   out_4188113604629444660[61] = 0.0;
   out_4188113604629444660[62] = 0.0;
   out_4188113604629444660[63] = 0.0;
   out_4188113604629444660[64] = 0.0;
   out_4188113604629444660[65] = 0.0;
   out_4188113604629444660[66] = 0.0;
   out_4188113604629444660[67] = 0.0;
   out_4188113604629444660[68] = 0.0;
   out_4188113604629444660[69] = 0.0;
   out_4188113604629444660[70] = 1.0;
   out_4188113604629444660[71] = 0.0;
   out_4188113604629444660[72] = 0.0;
   out_4188113604629444660[73] = 0.0;
   out_4188113604629444660[74] = 0.0;
   out_4188113604629444660[75] = 0.0;
   out_4188113604629444660[76] = 0.0;
   out_4188113604629444660[77] = 0.0;
   out_4188113604629444660[78] = 0.0;
   out_4188113604629444660[79] = 0.0;
   out_4188113604629444660[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_9191422028397862659) {
   out_9191422028397862659[0] = state[0];
   out_9191422028397862659[1] = state[1];
   out_9191422028397862659[2] = state[2];
   out_9191422028397862659[3] = state[3];
   out_9191422028397862659[4] = state[4];
   out_9191422028397862659[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_9191422028397862659[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_9191422028397862659[7] = state[7];
   out_9191422028397862659[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3163730143474970705) {
   out_3163730143474970705[0] = 1;
   out_3163730143474970705[1] = 0;
   out_3163730143474970705[2] = 0;
   out_3163730143474970705[3] = 0;
   out_3163730143474970705[4] = 0;
   out_3163730143474970705[5] = 0;
   out_3163730143474970705[6] = 0;
   out_3163730143474970705[7] = 0;
   out_3163730143474970705[8] = 0;
   out_3163730143474970705[9] = 0;
   out_3163730143474970705[10] = 1;
   out_3163730143474970705[11] = 0;
   out_3163730143474970705[12] = 0;
   out_3163730143474970705[13] = 0;
   out_3163730143474970705[14] = 0;
   out_3163730143474970705[15] = 0;
   out_3163730143474970705[16] = 0;
   out_3163730143474970705[17] = 0;
   out_3163730143474970705[18] = 0;
   out_3163730143474970705[19] = 0;
   out_3163730143474970705[20] = 1;
   out_3163730143474970705[21] = 0;
   out_3163730143474970705[22] = 0;
   out_3163730143474970705[23] = 0;
   out_3163730143474970705[24] = 0;
   out_3163730143474970705[25] = 0;
   out_3163730143474970705[26] = 0;
   out_3163730143474970705[27] = 0;
   out_3163730143474970705[28] = 0;
   out_3163730143474970705[29] = 0;
   out_3163730143474970705[30] = 1;
   out_3163730143474970705[31] = 0;
   out_3163730143474970705[32] = 0;
   out_3163730143474970705[33] = 0;
   out_3163730143474970705[34] = 0;
   out_3163730143474970705[35] = 0;
   out_3163730143474970705[36] = 0;
   out_3163730143474970705[37] = 0;
   out_3163730143474970705[38] = 0;
   out_3163730143474970705[39] = 0;
   out_3163730143474970705[40] = 1;
   out_3163730143474970705[41] = 0;
   out_3163730143474970705[42] = 0;
   out_3163730143474970705[43] = 0;
   out_3163730143474970705[44] = 0;
   out_3163730143474970705[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3163730143474970705[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3163730143474970705[47] = -dt*stiffness_front*state[0]/state[1];
   out_3163730143474970705[48] = -dt*stiffness_front*state[0]/state[1];
   out_3163730143474970705[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3163730143474970705[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3163730143474970705[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3163730143474970705[52] = dt*stiffness_front*state[0]/state[1];
   out_3163730143474970705[53] = -9.8100000000000005*dt;
   out_3163730143474970705[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3163730143474970705[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3163730143474970705[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3163730143474970705[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3163730143474970705[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3163730143474970705[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3163730143474970705[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3163730143474970705[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3163730143474970705[62] = 0;
   out_3163730143474970705[63] = 0;
   out_3163730143474970705[64] = 0;
   out_3163730143474970705[65] = 0;
   out_3163730143474970705[66] = 0;
   out_3163730143474970705[67] = 0;
   out_3163730143474970705[68] = 0;
   out_3163730143474970705[69] = 0;
   out_3163730143474970705[70] = 1;
   out_3163730143474970705[71] = 0;
   out_3163730143474970705[72] = 0;
   out_3163730143474970705[73] = 0;
   out_3163730143474970705[74] = 0;
   out_3163730143474970705[75] = 0;
   out_3163730143474970705[76] = 0;
   out_3163730143474970705[77] = 0;
   out_3163730143474970705[78] = 0;
   out_3163730143474970705[79] = 0;
   out_3163730143474970705[80] = 1;
}
void h_25(double *state, double *unused, double *out_528145520964278048) {
   out_528145520964278048[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5065442243167869719) {
   out_5065442243167869719[0] = 0;
   out_5065442243167869719[1] = 0;
   out_5065442243167869719[2] = 0;
   out_5065442243167869719[3] = 0;
   out_5065442243167869719[4] = 0;
   out_5065442243167869719[5] = 0;
   out_5065442243167869719[6] = 1;
   out_5065442243167869719[7] = 0;
   out_5065442243167869719[8] = 0;
}
void h_24(double *state, double *unused, double *out_103988344712301953) {
   out_103988344712301953[0] = state[4];
   out_103988344712301953[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6753258679036973910) {
   out_6753258679036973910[0] = 0;
   out_6753258679036973910[1] = 0;
   out_6753258679036973910[2] = 0;
   out_6753258679036973910[3] = 0;
   out_6753258679036973910[4] = 1;
   out_6753258679036973910[5] = 0;
   out_6753258679036973910[6] = 0;
   out_6753258679036973910[7] = 0;
   out_6753258679036973910[8] = 0;
   out_6753258679036973910[9] = 0;
   out_6753258679036973910[10] = 0;
   out_6753258679036973910[11] = 0;
   out_6753258679036973910[12] = 0;
   out_6753258679036973910[13] = 0;
   out_6753258679036973910[14] = 1;
   out_6753258679036973910[15] = 0;
   out_6753258679036973910[16] = 0;
   out_6753258679036973910[17] = 0;
}
void h_30(double *state, double *unused, double *out_7353127129789771137) {
   out_7353127129789771137[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7583775201675118346) {
   out_7583775201675118346[0] = 0;
   out_7583775201675118346[1] = 0;
   out_7583775201675118346[2] = 0;
   out_7583775201675118346[3] = 0;
   out_7583775201675118346[4] = 1;
   out_7583775201675118346[5] = 0;
   out_7583775201675118346[6] = 0;
   out_7583775201675118346[7] = 0;
   out_7583775201675118346[8] = 0;
}
void h_26(double *state, double *unused, double *out_8296636982691433572) {
   out_8296636982691433572[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1323938924293813495) {
   out_1323938924293813495[0] = 0;
   out_1323938924293813495[1] = 0;
   out_1323938924293813495[2] = 0;
   out_1323938924293813495[3] = 0;
   out_1323938924293813495[4] = 0;
   out_1323938924293813495[5] = 0;
   out_1323938924293813495[6] = 0;
   out_1323938924293813495[7] = 1;
   out_1323938924293813495[8] = 0;
}
void h_27(double *state, double *unused, double *out_75170363712199469) {
   out_75170363712199469[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5409011889874693435) {
   out_5409011889874693435[0] = 0;
   out_5409011889874693435[1] = 0;
   out_5409011889874693435[2] = 0;
   out_5409011889874693435[3] = 1;
   out_5409011889874693435[4] = 0;
   out_5409011889874693435[5] = 0;
   out_5409011889874693435[6] = 0;
   out_5409011889874693435[7] = 0;
   out_5409011889874693435[8] = 0;
}
void h_29(double *state, double *unused, double *out_350364425996705358) {
   out_350364425996705358[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8094006545989510530) {
   out_8094006545989510530[0] = 0;
   out_8094006545989510530[1] = 1;
   out_8094006545989510530[2] = 0;
   out_8094006545989510530[3] = 0;
   out_8094006545989510530[4] = 0;
   out_8094006545989510530[5] = 0;
   out_8094006545989510530[6] = 0;
   out_8094006545989510530[7] = 0;
   out_8094006545989510530[8] = 0;
}
void h_28(double *state, double *unused, double *out_5076843631373045114) {
   out_5076843631373045114[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3011607528919979956) {
   out_3011607528919979956[0] = 1;
   out_3011607528919979956[1] = 0;
   out_3011607528919979956[2] = 0;
   out_3011607528919979956[3] = 0;
   out_3011607528919979956[4] = 0;
   out_3011607528919979956[5] = 0;
   out_3011607528919979956[6] = 0;
   out_3011607528919979956[7] = 0;
   out_3011607528919979956[8] = 0;
}
void h_31(double *state, double *unused, double *out_3475871511319763009) {
   out_3475871511319763009[0] = state[8];
}
void H_31(double *state, double *unused, double *out_697730822060462019) {
   out_697730822060462019[0] = 0;
   out_697730822060462019[1] = 0;
   out_697730822060462019[2] = 0;
   out_697730822060462019[3] = 0;
   out_697730822060462019[4] = 0;
   out_697730822060462019[5] = 0;
   out_697730822060462019[6] = 0;
   out_697730822060462019[7] = 0;
   out_697730822060462019[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2111248365578988423) {
  err_fun(nom_x, delta_x, out_2111248365578988423);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7094079730301204247) {
  inv_err_fun(nom_x, true_x, out_7094079730301204247);
}
void car_H_mod_fun(double *state, double *out_4188113604629444660) {
  H_mod_fun(state, out_4188113604629444660);
}
void car_f_fun(double *state, double dt, double *out_9191422028397862659) {
  f_fun(state,  dt, out_9191422028397862659);
}
void car_F_fun(double *state, double dt, double *out_3163730143474970705) {
  F_fun(state,  dt, out_3163730143474970705);
}
void car_h_25(double *state, double *unused, double *out_528145520964278048) {
  h_25(state, unused, out_528145520964278048);
}
void car_H_25(double *state, double *unused, double *out_5065442243167869719) {
  H_25(state, unused, out_5065442243167869719);
}
void car_h_24(double *state, double *unused, double *out_103988344712301953) {
  h_24(state, unused, out_103988344712301953);
}
void car_H_24(double *state, double *unused, double *out_6753258679036973910) {
  H_24(state, unused, out_6753258679036973910);
}
void car_h_30(double *state, double *unused, double *out_7353127129789771137) {
  h_30(state, unused, out_7353127129789771137);
}
void car_H_30(double *state, double *unused, double *out_7583775201675118346) {
  H_30(state, unused, out_7583775201675118346);
}
void car_h_26(double *state, double *unused, double *out_8296636982691433572) {
  h_26(state, unused, out_8296636982691433572);
}
void car_H_26(double *state, double *unused, double *out_1323938924293813495) {
  H_26(state, unused, out_1323938924293813495);
}
void car_h_27(double *state, double *unused, double *out_75170363712199469) {
  h_27(state, unused, out_75170363712199469);
}
void car_H_27(double *state, double *unused, double *out_5409011889874693435) {
  H_27(state, unused, out_5409011889874693435);
}
void car_h_29(double *state, double *unused, double *out_350364425996705358) {
  h_29(state, unused, out_350364425996705358);
}
void car_H_29(double *state, double *unused, double *out_8094006545989510530) {
  H_29(state, unused, out_8094006545989510530);
}
void car_h_28(double *state, double *unused, double *out_5076843631373045114) {
  h_28(state, unused, out_5076843631373045114);
}
void car_H_28(double *state, double *unused, double *out_3011607528919979956) {
  H_28(state, unused, out_3011607528919979956);
}
void car_h_31(double *state, double *unused, double *out_3475871511319763009) {
  h_31(state, unused, out_3475871511319763009);
}
void car_H_31(double *state, double *unused, double *out_697730822060462019) {
  H_31(state, unused, out_697730822060462019);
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
