function [sig_stft, n_stft, t_stft, f_stft] = mystft(signal,WindowLength,options)
    % calculat short term fourier transform of a mono signal
    arguments
        signal double
        WindowLength (1,1) double {mustBeGreaterThanOrEqual(WindowLength,2)}
        options.WindowType string {mustBeMember(options.WindowType,...
            ["hann","hamming","blackman","flattopwin"])} = "hann"
        options.Overlap (1,1) double = floor(0.75*numel(WindowLength))
        options.FrequencyRange string {mustBeMember(options.FrequencyRange,...
            ["onesided","centered","twosided"])} = "centered"
        options.FFTLength (1,1) double = 2^nextpow2(WindowLength + 1);
        options.Fs (1,1) double
    end
    
    % define hopsize
    hopsize = WindowLength - options.Overlap;
    
    % preallocate and get hop vector
    n_stft = 1:hopsize:size(signal,1);
    sig_stft = zeros(options.FFTLength,size(n_stft,2));

    for n = 1:floor(size(signal,1)/hopsize)
        % smaller window for rest of signal at the end
        if n == floor(size(signal,1)/hopsize)
            N_local = mod(size(signal,1),WindowLength);
            % skip if smaller than 2
            if N_local == 1
                continue
            end
        else
            N_local = WindowLength;
        end

        % get start and end points for current block
        start_n = int64((n-1)*hopsize + 1); 
        end_n = int64(start_n + N_local);
        time_sig = signal(start_n:end_n);

        % get window-function from options and calc. window
        winf = str2func(options.WindowType);
        win = winf(N_local+1,"periodic");

        % calc stft
        sig_stft(:,n) = fft(time_sig.*win,options.FFTLength)/sum(win);
    end
    
    if options.FrequencyRange == "onesided"
        sig_stft = 2*sig_stft(1:options.FFTLength/2+1,:);
        
    elseif options.FrequencyRange == "centered"
        sig_stft = [sig_stft(options.FFTLength/2+1:end,:);...
            sig_stft(1:options.FFTLength/2,:)];
    end

    % if Fs was given get time and frequency vectors
    if exist("options.Fs","var")
        t_stft = (n_stft-1)./options.Fs;
        if options.FrequencyRange == "onesided"
            f_stft = options.Fs*(0:options.FFTLength/2)/options.FFTLength;
        elseif options.FrequencyRange == "centered"
            f_stft = options.Fs*(-options.FFTLength/2+1:options.FFTLength/2)/options.FFTLength;
        elseif options.FrequencyRange == "twosided"
            f_stft = options.Fs*(0:options.FFTLength-1)/options.FFTLength;
        end
    else
        t_stft = "No sampling frequency was defined, thus no time vector could be calculated";
        f_stft = "No sampling frequency was defined, thus no frequency vector could be calculated";
    end
end