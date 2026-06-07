function [p_mask_psy, redflag] = Clipper(p_mask_psy)
    redflag = 0;
    if max(abs(p_mask_psy))>1/3
        redflag = 1;
    end
    
    p_mask_psy(p_mask_psy < 0) = 0;
    p_mask_psy(p_mask_psy > 1/3) = 1/3;