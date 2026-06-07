function psybloc = psychofilt(blockMask,psymat,hpflag)
% blockMask     mask matrix of current saved HPSS blocks - odf scaled
% psymat        psychomatrix generated in function psychomat   
% hp_flag       is 1 for harmonic and 0 for percussive
    
    b_len = length(blockMask);
    %hist_len = size(blockMask,2);
    mat_len = size(psymat,2);
    %psyblocmat = zeros(size(blockMask));
    psybloc= zeros(b_len,1);
    
    for ii = 1:b_len
        p_temp = 0;
        for jj = 1:mat_len           
            for kk =1:b_len
                p_temp1 = abs(psymat(kk,jj,ii)*(hpflag-blockMask(kk,end-jj+1)*(2*hpflag-1)));
                if p_temp1 >p_temp
                    p_temp = p_temp1;
                end
%                 if p_temp1 < p_temp
%                     p_temp = p_temp1;
%                 end
               % p_temp1 = max(Elon1,psymat(:,:,jj).*MaskPerc(jj,ii));
        %Elon2 = max(Elon2,pfmatrix(:,:,jj).*MaskHarm(jj,ii));
        %Elon = Elon + pfmatrix(:,:,jj).*MaskPerc(jj,ii);
%             if ii > ps_length-t0+1
%                 Elon_mask(jj,ii) = sum(sum(flip(pfmatrix(:,:,jj),2).*MaskPerc(jj,ii-ps_length+t0:ii+t0-1)));
             end
        end
        psybloc(ii) = hpflag-p_temp*(2*hpflag-1);
    end
%    if ii > t0 % Postion in pfMatrix of true value
%         Elon_mask1(1:end-1,ii-t0+1:ii+ps_length-t0) = max(Elon_mask1(1:end-1,ii-t0+1:ii+ps_length-t0),Elon1);
%         %Elon_mask2(1:end-1,ii-t0+1:ii+ps_length-t0) = max(Elon_mask2(1:end-1,ii-t0+1:ii+ps_length-t0),Elon2);
%         %Elon_mask(1:end-1,ii-t0+1:ii+ps_length-t0) = Elon_mask(1:end-1,ii-t0+1:ii+ps_length-t0)+Elon;
%    end
end