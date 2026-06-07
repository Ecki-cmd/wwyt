%% AUDIO EINLESEN
% -----------------------------------------------------
close all
clear


%% Audiofile öffnen
[filename,filepath]=uigetfile('.wav','select Audio File');
fn=strcat(filepath,filename); % Filename und Pfad verbinden
[x,fs] = audioread(fn);

%% Analyseparameter
N=1024/4;
OL=512/4;
w=sqrt(hanning(N));

% zeitliche Glättung (KFT)
Bt=0.3;
At=[1 Bt-1];
% spektrale Glättung (KFT)
Bs=0.3;
As=[1 Bs-1];

% Maskenschwellwerte
lowthresh=1.5;
highthresh=2.5;
relthresh=0;
regthresh=10^-7;

% Maskenglättung
fb_release=0.96;
fb_attack=0.2;


% Darstellungen
mknr=10; % KFT-Bin für zeitl. Maskenverlauf


%% Blockaufteilung
% x_buf=buffer(x(:,1),N,OL,'nodelay');% links
% X=1/N*fft(x_buf.*w);
% X_h=(X(1:end/2+1,:));

% xRbuf=buffer(x(:,2),N,OL,'nodelay');% rechts
% XR=fft(xRbuf.*w);
% XRh=(XR(1:end/2+1,:));
xsynth=zeros(length(x),4); % size(x)
for idx_lr=1:2
    
    %% Blockaufteilung
    x_buf=buffer(x(:,idx_lr),N,OL,'nodelay');% links
    X=1/N*fft(x_buf.*w);
    X_h=(X(1:end/2+1,:));
    
    %% Maske erstellen
    
    % temporal smoothing
    % freqz(Bt,At,1024,44100)
    absX_h_tfilt=filter(Bt,At,abs(X_h'))';
    
    % spectral smoothing
    %freqz(Bs,As,1024,44100)
    absX_h_tsfilt=filtfilt(Bs,As,absX_h_tfilt);
    
    % Normierung durch Quotient + Clipping
    q_absX_h_tsf=absX_h_tsfilt(:,2:end)./(absX_h_tsfilt(:,1:end-1)+regthresh)-lowthresh; % Quotient MINUS Offset
    
    q_absX_h_tsf_cliplow=max(q_absX_h_tsf,0);
    q_absX_h_tsf_clip=min(q_absX_h_tsf_cliplow,highthresh-lowthresh);
    q_absX_h_tsf_clip=1/(highthresh-lowthresh)*q_absX_h_tsf_clip;
    
    % reliability_check => nur Framebins behandeln, die tatsächlich rel.
    % Signalenergie tragen
    gain=ones(size(absX_h_tsfilt));
    gain(absX_h_tsfilt<=relthresh)=0;
    in_mask=q_absX_h_tsf_clip.*gain(:,1:end-1);
    
    
    % figure,
    % t=1/fs*(OL:OL:size(in_mask,2)*OL);
    % f=fs/N*[1:round(3/4*N/2)];
    % imagesc(t,f,in_mask(1:length(f),1:2500))
    % title('Spektral detektierte Events / Onsets - Zeitausschnitt')
    % xlabel('Zeit t/[s]')
    % ylabel('Frequenz f/[Hz]')
    
    % Maskenglättung ******************************************************
    % Peak-Follower
    % a peak-envelope-follower individual for each sample in a signal-block
    % in relation to the previous signal-block
    
    %n...block-size
    %t...block-index
    %i...block-array-index
    %fb...release-multiplicator
    %oba...outputblockarray
    %iba...inputblockarray
    
    %A continuous stream of samples is devided into block-arrays of block-size n.
    %So we have now the t-th block, n samples before we had the (t-1)-th block aso.
    % block_peak_env~ :
    
    %if ( iba[i][t] >= (fb*oba[i][t-1]) ) .... for all 0 <= i < n
    %then : oba[i][t] = iba[i][t]
    %else : oba[i][t] = fb * oba[i][t-1] .... for 0 <= fb <= 1
    
    out_mask=zeros(size(in_mask));
    out_mask(:,1)=in_mask(:,1);
    for tt=2:size(in_mask,2)
        out_mask(:,tt)=fb_release*out_mask(:,tt-1);
        indOk=find(in_mask(:,tt)>=fb_release*out_mask(:,tt-1));
        out_mask(indOk,tt)=in_mask(indOk,tt);
    end
    
    % zeitl. Tiefpassfilterung
    
    % a first order lowpass individual for each sample in a signal-block in
    % relation to the previous signal-block
    
    % n...block-size
    % t...block-index
    % i...block-array-index
    % fb...feedback-multiplicator
    % ff...feedforward-multiplicator = (1 - fb)
    % oba...outputblockarray
    % iba...inputblockarray
    
    % A continuous stream of samples is devided into block-arrays of block-size n.
    % So we have now the t-th block, n samples before we had the (t-1)-th block aso.
    % block_lp1~ :
    
    %oba[i][t] = ff * iba[i][t] + fb * oba[i][t-1] ....
    %.... for all 0 <= i < n
    %.... for 0 <= fb <= 1
    %.... ff = (1 - fb)
    
    B=1-fb_attack;
    A=[1 -fb_attack];
    mask=filter(B,A,out_mask')'; % entlang der Zeitachse
    mask2=1-mask;
    
    % figure,plot(t,mask(mknr,:),'r')
    % t=1/fs*(OL:OL:size(mask,2)*OL);
    % hold on,plot(t,in_mask(mknr,:),'b')
    % hold on,plot(t,out_mask(mknr,:),'k')
    % title(['Maskenverlauf - Zeitausschnitt - Binnr.: ' num2str(mknr)])
    % xlabel('Zeit t/[s]')
    % ylabel('normiertes Gewicht')
    % legend({'Masken Gewicht','lim. norm. Gain','Peak-follower von l.n.Gain'})
    
    %% overlap & add
    for idx_trans=1:2
        
        switch idx_trans
            case 1
                Xmod=mask.*X_h(:,2:end);%               
            case 2
                Xmod=mask2.*X_h(:,2:end);
        end
        ch_idx=idx_trans+2*(idx_lr-1);
        lb=1;
        ub=OL;
        for ii=1:size(Xmod,2)
            xsynth_h=real(ifft(Xmod(:,ii),N,'symmetric')).*w;
            xsynth(N/2+(lb:lb+N-1),ch_idx)=xsynth(N/2+(lb:lb+N-1),ch_idx)+xsynth_h;
            lb=ub+1;
            ub=ub+OL;
        end
        
    end
end
 xsynth=N*xsynth;

% kanalbelegung:
% ch1 l original
% ch2 r original
% ch3 l transients
% ch4 r transients
% ch5 l reminder
% ch6 r reminder

audiowrite([fn(1:end-4) '_trans.wav'],[x;xsynth(:,[1,3]);xsynth(:,[2,4])],fs,'BitsPerSample',32)
 
% sound(0.6/max(abs(x(:,1)))*256*xsynth(1:10*fs,[2,4]),fs,16)
% sound(0.6/max(abs(x(:,1)))*256*xsynth(1:10*fs,[1,3]),fs,16)
% sound(0.6/max(abs(x(:,1)))*(xsynth(1:10*fs,[1,3])+xsynth(1:10*fs,[2,4])-x(1:10*fs,:)),fs,16)
% sound(0.6/max(abs(x(:,1)))*x(1:10*fs,1),fs,16)
% sound(0.6/max(max(abs(xsynth(:,[2,4]))))*xsynth(1:10*fs,[2,4]),fs,16)
% xsynth1=xsynth;
% % Extrahierte Onsets
% sound(0.6/max(abs(xsynth1))*xsynth1(1:10*fs,1),fs,16)
%sound(0.9/max(abs(x(:,1)))*x(1:4*fs,1),fs,16)


% mask2=1-mask;
% Xmod2=mask2.*XLh(:,2:end);
% xsynth=zeros(length(x),1); % size(x)
% lb=1;
% ub=OL;
% for ii=1:size(Xmod2,2)
%    xsynth_h=real(ifft(Xmod2(:,ii),N)).*w;
%    xsynth(lb:lb+N-1,1)=xsynth(lb:lb+N-1,1)+xsynth_h;
%    lb=ub+1;
%    ub=ub+OL;
% end
% sound(0.6/max(abs(xsynth))*xsynth(1:10*fs,1),fs,16)
%
%
% xsynth_test=xsynth+xsynth1;
%
% figure
% plot(x(:,1)/max(abs(x(:,1))))
% hold on
% plot([zeros(128,1);xsynth_test(:,1)/max(abs(xsynth_test(:,1)))]);%-[x(:,1)/max(abs(x(:,1)));zeros(128,1)])
%
% xtest2=[zeros(128,1);xsynth_test(:,1)/max(abs(xsynth_test(:,1)))]-[x(:,1)/max(abs(x(:,1)));zeros(128,1)];
% sound(0.6/max(abs(xtest2))*xtest2(1:10*fs,1),fs,16)
% sound(0.6/max(abs(xsynth_test))*xsynth_test(1:10*fs,1),fs,16)
% sound(0.6/max(abs(x(:,1)))*x(1:10*fs,1),fs,16)