function location = EnvelopeFollower(sigmono,N,windfunc,ss,dtype,etype,pp)
    m_start = -1*ceil(N/2);
    m_end = floor(N/2);

    % preallocate
    m = 1:ss:size(sigmono,1); % step variable m
    E = zeros(size(m));
    deltaE = zeros(size(m)-1);

    % start and endcount, so the envelope is following the whole
    % signal, and not only where a whole window fits
    startcount = round(N/2);
    endcount = 0;

    for i = 1:size(m,2)
        % incrementing the endcount, when approaching the end of the signal
        if m(i) > size(sigmono,1) - m_end - 1
            endcount = endcount + ss;
        end
        
        % selecting the part of the signal, with varying windowlength
        % according to the possible length from the start and end
        x_nm = abs(sigmono(m(i) + m_start + startcount + endcount:...
            m(i) + m_end - startcount - endcount - 1));
        N_local = size(x_nm,1);
        w = windfunc(N_local,"periodic");
        if etype == "absolute"
            E(i) = 1/N_local*sum(x_nm.*w);
        elseif etype == "quadratic"
            E(i) = 1/N_local*sum(x_nm.^2.*w);
        end
        
        if startcount > 0
            startcount = startcount - ss;
        end
        % do not let startcount get negative
        if startcount < 0
            startcount = 0;
        end
        
        % difference for sharp peaks and peak detection
        if i > 2
            if dtype == "lin"
                deltaE(i) = E(i) - E(i-1);
            elseif dtype == "log"
                deltaE(i) = log(E(i)) - log(E(i-1));
            end
        end

    end
    
%     plot(deltaE)
    [b, a] = butter(4,0.03,"low");
    deltaE_lp = filtfilt(b,a,deltaE);
    [~, ploc] = findpeaks(deltaE_lp,"MinPeakProminence",pp*max(deltaE_lp));
    location = ploc.*size(sigmono,1)./size(deltaE_lp,2);
end