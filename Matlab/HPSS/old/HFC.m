function location = HFC(sigmono,N,windfunc,hs,pp)
    
    m_start = -1*ceil(N/2);
    m_end = floor(N/2);

    % preallocate
    m = 1:hs:size(sigmono,1); % step variable m
    E_tilde = zeros(size(m));

    % start and endcount, so the envelope is following the whole
    % signal, and not only where a whole window fits
    startcount = round(N/2);
    endcount = 0;

    for i = 1:size(m,2)
        % incrementing the endcount, when approaching the end of the signal
        if m(i) > size(sigmono,1) - m_end - 1
            endcount = endcount + hs;
        end
        
        % selecting the part of the signal, with varying windowlength
        % according to the possible length from the start and end
        x_nm = abs(sigmono(m(i) + m_start + startcount + endcount:...
            m(i) + m_end - startcount - endcount - 1));
        N_local = size(x_nm,1);
        w = windfunc(N_local,"periodic");
        X_nm = 2.*abs(fft(x_nm.*w))./sum(w);
        Wk = (0:N_local-1);
        E_tilde(i) = 1/N_local.*sum(Wk*X_nm.^2);
        
        if startcount > 0
            startcount = startcount - hs;
        end
        % do not let startcount get negative
        if startcount < 0
            startcount = 0;
        end
        

    end
    
    nanidx = isnan(E_tilde);
    E_tilde(nanidx) = 0;
    [b, a] = butter(4,0.05,"low");
    E_tilde_lp = filtfilt(b,a,E_tilde);
    plot(E_tilde_lp)
    [~, ploc] = findpeaks(E_tilde_lp,"MinPeakProminence",pp*max(E_tilde_lp));
    location = ploc.*size(sigmono,1)./size(E_tilde_lp,2);
end