function [psymat,t0] = psychomat(ratio_time,ratio_frequency,duration,fft_length,fs)
    %Create a Psychoacoustic filter Matrix for Spectralmask in time and freq
    %Frequency span is 1 quinte
    %ratio_frequency :  where filter starts in % from frequency pin
    %ratio_time:        how many % of duration is attack
    %duration :         how long this filter lasts in ms
    
    duration = round((duration/1000)*fs/fft_length);
    windowlength = fft_length/2+1;
    psymat = zeros(windowlength,duration,windowlength);
    tau1 = round(duration*ratio_time);
    tau2 = round(duration*(1-ratio_time));
    if tau2<1
        tau2=1;
    end

    for k = 1:windowlength
        %duration_k = round(duration*exp(-k/(windowlength/5)));

        upper = 3*round(ratio_frequency*k)/2;   %Quinte
        tau3 = round(k-round(ratio_frequency*k));
        tau4 = round(upper-k);
        if upper > windowlength
            upper = windowlength;
        end
        fpoints = round(ratio_frequency*k):upper;

     
        for ii = fpoints(1):fpoints(end)
            for jj = 1:duration
                %Time attack/Release
                if jj < tau1
                    psymat(ii,jj,k) = (1-exp(-jj/(tau1/5)));
                else
                    psymat(ii,jj,k) = exp(-(jj-tau1)/(tau2/3));
                end
                %Frequency attack/Release
                if ii < k
                    psymat(ii,jj,k) = psymat(ii,jj,k)*(1-exp(-(ii-fpoints(1))/(tau3/5)));
                else
                    psymat(ii,jj,k) = psymat(ii,jj,k)*exp(-((ii-k))/(tau4/5));
                end
            end
        end
        %psymat(:,:,k)=psymat(:,:,k)./sum(sum(psymat(:,:,k)));
    end
    if tau1 > 0
        t0 = tau1;
    else
        t0 = 1 ;
    end
end
