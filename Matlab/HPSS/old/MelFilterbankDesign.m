

function FilterMatrix = MelFilterbankDesign(NFFT, M, OverlapFlag, fs, plotFlag)

% MelFilterbankDesign.m
% 
% Design einer Mel-Filterbank für M Filter (inkl. DC) mit/ohne Überlappung
% 
% Eingabeargumente
%
% NFFT ........ Länge der DFT in Samples
% M ........... Anzahl der Frequenzbänder der Mel-Filterbank 
% OverlapFlag.. 1 für überlappend und 0 für NICHT überlappend  
% fs .......... Abtastrate in Hz für die Anwendung
% plotFlag .... 0/1 stellt resultierende Mel-Filterbank (FilterMatrix) dar
% 
%
% Ausgabeargumente
%
% FilterMatrix [M x NFFT/2+1] ..... ist eine Mel-Filterbank definiert an diskreten
% Frequnzpunkten der DFT mit NFFT Punkten


%% Umrechnung Mel in Frequenz und Frequenz in Mel Werte
%%
% Umrechnungsfunktionen - anonyme Funktionen
mel2f = @(m) 700*(exp(m./1127.01048)-1);
f2mel = @(f) 1127.01048*log(1+f/700);

%% Frequenzstützstellen der DFT
%%
dfreq = 0 : fs/NFFT : fs/2;

%% Entwurf der Mel-Filterbank
%%
Melmax = f2mel(fs/2);

if M < 5
    msg = 'Anzahl der Mel-Bänder zu gering';
    error(msg)
end

FilterMatrix = zeros(M,NFFT/2+1);   % Vorallozieren der Filtermatrix

if OverlapFlag == 1             % überlappende Filterbänke
    
    m = linspace(0,Melmax,M);   % Melwerte der Stützstellen
    f = mel2f(m);               % Frequenzwerte der Stützstellen
    deltaf = diff(f);           % Bandbreiten
    w = deltaf(1)./deltaf;      % Gewichte
    
    % Ausnahmen
    FilterMatrix(1,:) = interp1([f(1:2),f(end)],[w(1),0,0],dfreq,'linear');
    FilterMatrix(2,:) = interp1([f(1:3),f(end)],[0,w(2),0,0],dfreq,'linear');
    FilterMatrix(M-1,:) = interp1([f(1),f(end-2:end)],[0,0,w(end),0],dfreq,'linear');
    FilterMatrix(M,:) = interp1([f(1),f(end-1:end)],[0,0,w(end)],dfreq,'linear');
    
    % Prototypen
    for ii = 3:M-2
        FilterMatrix(ii,:) = interp1([f(1),f(ii-1:ii+1),f(end)],[0,0,w(ii),0,0],dfreq,'linear');
    end
    
else
    % nichtüberlappende Filterbänke
    m = linspace(0,Melmax,M+1); % Melwerte der Stützsstellen
    f = mel2f(m);               % Frequenzwerte der Stützstellen
    deltaf = diff(f);           % Bandbreiten
    w = deltaf(1)./deltaf;      % Gewichte
    
    FilterMatrix(1,:) = interp1([f(1:2) f(2)*1.01 fs/2],[w(1),w(1),0,0],dfreq,'linear');
    FilterMatrix(M,:) = interp1([0 f(end-1)*0.99,f(end-1:end)],[0,0,w(end),w(end)],dfreq,'linear');
    
    for ii = 2:M-1
        FilterMatrix(ii,:) = interp1([0 f(ii)*0.99,f(ii:ii+1),f(ii+1)*1.01 fs/2],[0 0,w(ii),w(ii),0,0],dfreq,'linear');
    end
    
end

if plotFlag == 1
    % Darstellung der erstellten Mel-Filtermatrix
    figure, imagesc(FilterMatrix),title('Mel-Filterbank'),xlabel('DFT-Bin'),ylabel('Mel-Band'),
    figure, surf(FilterMatrix,'EdgeColor','none'),view(0,90),title('Mel-Filterbank'),xlabel('DFT-Bin'),ylabel('Mel-Band'),zlabel('Gewicht')
    figure, plot(FilterMatrix(:,:)'),title('Mel-Filterbank'),xlabel('DFT-Bin'),ylabel('Gewicht'),legend(num2str([1:M]'))
end

end
