function y = sensitivity(x,alpha)

if alpha == 0
    y = x;
elseif alpha > 0
    alpha = 1/ alpha;
    x_m = 1 + alpha/sqrt(2);
    y_m = 0 - alpha/sqrt(2);

    r = sqrt(1+2*alpha/sqrt(2) + alpha^2);

    y = y_m + sqrt(r^2 - (x - x_m).^2);
    
elseif alpha < 0
    alpha=1/alpha;
    alpha = abs(alpha);
    x_m = 0 - alpha/sqrt(2);
    y_m = 1 + alpha/sqrt(2);

    r = sqrt(1+2*alpha/sqrt(2) + alpha^2);
    y = y_m - sqrt(r^2 - (x - x_m).^2);
end
end
