clear
order = 4;
len = 2^order;
in = ones(1,len);
for n = 1:len
    % in(n) = sin(0.25 * (n - 1));
    in(n) = n-1;
end
win = hann(len+1);
win = win(1:end-1)';
sumwin = sum(win);
%%
in = in.*win.*sumwin;
out = fft(in).*2./sumwin; out(1) = out(1)/2;
out_r = real(out); out_i = imag(out);
out_abs = abs(out); out_phase = angle(out);

%%
out_oneside = out(1:len/2+1);
%%
clear
% A = [1 1 1 2 2 7 8 9 4];
A = 1:9;
x = int32(length(A)/2);
A_sort = sort(A);
m = A_sort(x);
disp(m)
disp("---")
for n = 1:length(A)
    A(5) = n;
    A_sort = sort(A);
    m = A_sort(x);
    disp(m)
end
disp("####")
%%
oktmid = [63.5,125,250,500,1000,2000,4000,8000];
ug = oktmid/sqrt(2);
og = oktmid*sqrt(2);