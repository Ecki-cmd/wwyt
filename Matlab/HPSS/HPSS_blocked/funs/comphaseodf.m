function [odf,odf_old,nu_c,nu_phi] = comphaseodf(yphi,ymag,odf_old,odf_temp,N)
    %% Phase Method
    lower_f = 1;
    upper_f = N/2; 
    
    %yphi_shift_1 = [ zeros(upper_f-lower_f+1,1) yphi(lower_f:upper_f,end)];
    %yphi_shift_2 = [ zeros(upper_f-lower_f+1,2) yphi(lower_f:upper_f,end)];
    d_phi = princarg(yphi(lower_f:upper_f,end) - 2*yphi(lower_f:upper_f,end-1) + yphi(lower_f:upper_f,end-2));
    nu_phi = 2/size(yphi(lower_f:upper_f,end),1) * sum(abs(d_phi),1);
    %% Complex Method
    %ymag_shift_1 = [zeros(upper_f-lower_f+1,1) ymag(lower_f:upper_f,1:end-1)];
    gamma = sqrt(ymag(lower_f:upper_f,end-1) .^ 2 + ymag(lower_f:upper_f,end) .^ 2 - ...
    ymag(lower_f:upper_f,end) .* ymag(lower_f:upper_f,end-1) .* cos(d_phi));
    nu_c = 2/size(ymag(lower_f:upper_f,end-1),1) * sum(gamma,1);
    
    %% Marry phase and Complex


        odf=(odf_temp+nu_phi*nu_c/mean(odf_old))/2;
    if odf<1
        odf=1;
    end

    if odf>2
        odf=2;
    end   

    odf_old  = cat(1,odf_old(2:end),nu_phi*nu_c); 

    if odf_old(end)==0
        odf_old(end)=1;
    end


end