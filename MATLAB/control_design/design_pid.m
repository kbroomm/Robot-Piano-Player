s = tf('s');
warning('off', 'all');

%% VALUE DEFINITIONS

% RCG's
rcg_Ts = 0.5; % Seconds
rcg_Tp = 0.3; % SecondsY
% Tr must be less then or equal to Tp

rcg_OS = 7; % Percent
rcg_PM = 65; % Degrees


% Control Values
CF = 1000; % Hz
DC = 100; % Percent -- Estimate that calculations account for half the CF.

Nh = 0.5;
Nc = DC/100;


% Space Conversions
Kjt = 8/(1e3 * 2*pi); % mm / rev --> m / rad
Ktj = 1/Kjt;

% Plant Model
ns = 785.55; % rad / m

Bm = 4.58e-5;
Bs = 7e-3;
Bb = 1e-3;
Kf = 5;

integrator = 1/(s + 1e-6);
Ym = (s*1.13480e-7 + (Bm + (Bs + 2*Bb + Kf/s)/ns^2))^-1;
Km = 0.009835;

Rw = 0.425; % Ohms
Lw = 2e-3; % H
Ye = 1/(Lw*s + Rw);
Gp = ((Ye*Km*Ym) / (1 + Ye*Km^2*Ym)) / s;

% H-Bridge Gain
Ga = 12;%/(1.35e-6*s + 1);

% Sensor Model
Ks = 4096/(360)*180/pi; % Count per rad
sensor_tau = 0.286e-3/4; % Seconds - From data sheet
sensor_sampling_period = 150e-6; % Seconds
sensor_sample_delay = sensor_sampling_period / 2; % Seconds
%sensor_Ds = (1 - sensor_sample_delay*s) / (sensor_tau * s + 1);
sensor_Ds = exp(-sensor_sample_delay * s);
Hs = Ks * sensor_Ds;


% Sensor Filter
wd =  ceil(abs(max(real(pole(minreal(Ga * Gp * Hs, 0.1))))))
%wd = 0.0100 * 1e4;
sensor_N = CF/(10*wd); % Total allowable Delay
%sensor_N = CF/(250); % Total allowable Delay
sensor_Nf = sensor_N - (Nh + Nc); %Filter delay -- what remains when accounting for overhead
sensor_beta = sensor_Nf/(1 + sensor_Nf);
sensor_tau = -1/(CF*log(sensor_beta));
sensor_Dh = CF/(sensor_N*s + CF);
Kh = 1/Ks;

% Feedback Path
H = Hs * Kh * sensor_Dh;
% Derivative Filter
sensor_sampling_period = 100e-6;
df_tau = 5 * sensor_sampling_period;

df_Nf = df_tau * CF;
df_N = df_Nf + Nc + Nh;
df_D = CF/(df_N*s + CF);

%% Finding Controller Zero's

wp = CF/df_N;
Dp = wp/(s*(s + wp));
GH = Ga*Gp*H;

Ko = margin(GH*Dp); %Ko is the ultimate gain of the sys using partial dynamics
[~,~,wxo,~] = margin(GH*Dp*Ko);%Wcg is the crossover frequency
figure;
nyquist(GH*Dp*Ko);
figure;
nyquist(Loop);
grid on;

OpenLoopBase = Ko * Dp * GH;

[Z,Dz,MaxPm] = ZeroSearch(OpenLoopBase, wxo);

Dtot = Dz*Dp;

%% Finding Gains

Loop = GH * Dtot;
figure;
nyquist(Loop);
grid on;


K = KSearch(Ko,Loop,rcg_PM);

[Kp, Ki, Kd] = PIDGains(K,wp,Z);


Gc = Kp + Ki/s + Kd*s*wp/(s + wp);

G = Ga * Gc * Gp;

test = G/(1 + G*H);

%% Tuning
K = 1;
KpTF = 2; KiTF = 0.1; KdTF = 0.25;
Kp_tuned = Kp*KpTF;
Ki_tuned = Ki*KiTF;
Kd_tuned = Kd*KdTF;

Gc = K*(Kp_tuned + Ki_tuned/s + Kd_tuned*s*wp/(s + wp));

G = Ga * Gc * Gp;

test = G/(1 + G*H);

%step(test);
