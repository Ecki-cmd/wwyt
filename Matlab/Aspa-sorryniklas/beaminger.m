clear
B = @(omega,Theta,alpha1,tau0)  1i/((alpha1-1)*tau0*omega)*(1-exp(-1i*tau0*(cos(Theta)-alpha1)));

Theta = linspace(0,2*pi,100);
f = 100; c = 343; delta = 0.02;
tau0 = delta/c;

alpha1 = -0.5;

for f = 0:10:10000
    omega = 2*pi*f;
    pol_c = B(omega,Theta,alpha1,tau0);
    
    polarplot(Theta,pol_c)
    ax = gca;
    ax.ThetaZeroLocation = 'top';

    title(['Frequency: ', num2str(f), ' Hz']);

    drawnow;
end