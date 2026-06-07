function location = onsetdet(signal,N,options)
    arguments 
        signal double
        N (1,1) double
        options.Type string {mustBeMember(options.Type,...
            ["EnvelopeFollower","HFC","SpectralDistance"])} = "EnvelopeFollower"
        options.WindowType string {mustBeMember(options.WindowType,...
            ["hann","hamming","blackman","flattopwin"])} = "hann"
        options.Hopsize (1,1) double = round(N/2)
        options.StepSize (1,1) double = 200
        options.DerivativeType string {mustBeMember(...
            options.DerivativeType,["lin","log"])} = "lin"
        options.EnvelopeType string {mustBeMember(...
            options.EnvelopeType,["quadratic","absolute"])} = "absolute"
        options.MinPeakProminence (1,1) double = 0
    end
    
    % Merge into Monosignal
    if size(signal,2) > 1
        sigmono = sum(signal,2)/size(signal,2);
    end
    
    % get options
    hs = options.Hopsize; % hop size for spectral analysis
    ss = options.StepSize; % step size for temporal analysis
    pp = options.MinPeakProminence; % min peak prominence for peak picking
    type = options.Type; % 
    dtype = options.DerivativeType;
    etype = options.EnvelopeType;
    disp(type)
    windfunc = str2func(options.WindowType);
    fun1 = str2func(type);

    if type == "EnvelopeFollower" % temporal features
        location = fun1(sigmono,N,windfunc,ss,dtype,etype,pp);
    elseif type == "HFC" % spectral features
        location = fun1(sigmono,N,windfunc,hs,pp);
    elseif type == "SpectralDistance"
        
    end
    
    
    
end