
    playLengthInSeconds = 240;
    outputFileName = "signal_hpss.wav"
    Fs = 44100;
    config_name = "config.txt";
    % Get number of input channels
    numChannels = 2;

    % Get configuration parameters
    config = get_config(config_name);

    fft_length = 256;
    
    % Calculate the number of blocks needed to get 200 ms (as suggested in [1]) 
    NBlocks = ceil(Fs*0.2/config.window_length);
    blocksize = fft_length;

    % Initialize all blocks to 0
    blocks = zeros(blocksize,NBlocks);
    p_mask = zeros(blocksize,NBlocks);
    
    %Overlab add counter
    count_OA = 1;
    % Create Pychomatrix
    [pfmatrix,t0] = psychomat(config.time_ratio,config.frequ_ratio,config.ps_length,fft_length/2+1);

    % Initialize count for output signal and input and output buffers
    count = 1;
    buffered_signal = zeros(blocksize-1,numChannels);
    signal_out_h = zeros(blocksize-1,numChannels*3);
    signal_out_p = zeros(blocksize-1,numChannels*3);
    signal_hpss_h = zeros(playLengthInSeconds*Fs,numChannels);
    signal_hpss_p = zeros(playLengthInSeconds*Fs,numChannels);
    signal_hpss = zeros(playLengthInSeconds*Fs,numChannels);

    % Get windowfunction from config
    winfun = str2func(config.window_type);
    win = winfun(config.window_length,"periodic");
    
    % Set up playback to audio device
    aplayback = audioDeviceWriter("SampleRate",Fs,...
            "BufferSize",config.window_length);
    
    % Alocations for Onset detection function
    odf_old = ones(5,1);
    odf = config.odf;

    % Do for as long as specified
    tic
    
    while toc <= playLengthInSeconds
        % Get signal from the streaming source
        signal = randn(blocksize*2-2,2);
        
        buffered_signal = sigbuff(signal,buffered_signal,1);

        %Wait two half windows to get one whole window
        % if count == 1
        %     continue
        % end

        blocknew = buffered_signal.*win; % get new block
        blocknew = fft(blocknew,fft_length,1)/sum(win); % fft
        
        blocknew = blocknew(1:fft_length/2+1,:); % one-sided
        blocknew(2:end-1,:) = 2*blocknew(2:end-1,:);
        
        % Add multichannel signals to monosignal to determine masks
        blocknew_mono =  sum(blocknew,2);

        % Append new block to block list and cycle oldest block out
        blocks = cat(2,blocks(:,2:end),blocknew_mono);
        
        % Calculation of the harmonic mask, by medianfiltering over all known
        % blocks
        magblocks_h = median(abs(blocks),2);
    
        % Calculation of the percussive mask, by medianfiltering over all
        % frequencies with specified frequency-filter-length
        fflis = round(config.frequencyFilterLength/(Fs/fft_length));
        magblocks_p = movmedian(abs(blocknew_mono),fflis,1);
    
        % Add both together to determine total magnitude in the bin
        magblocks_t = magblocks_p + magblocks_h;
        p_mask_new = magblocks_p < (magblocks_t.*config.Contribution_threshold);
        p_mask = cat(2,p_mask(:,2:end),p_mask_new);

        %ODF and Psychomask
        [odf,odf_old,~,~] = comphaseodf(angle(blocks),abs(blocks),odf_old,odf,fft_length);

        p_mask(:,end) = p_mask(:,end).*(odf - 1)*config.Onset_reduction;
        p_mask_psy = psychofilt(p_mask,pfmatrix,t0);
        h_mask_psy = 1 - p_mask_psy;

        % Create harmonic and percussive signal in frequency domain
        blockout_p = blocknew.*p_mask_psy;
        blockout_h = blocknew.*h_mask_psy;
        % blockout_h = blocknew;

        % Mirror the signal again since the signal was set to one side
        % beforehand
        blockout_h = [blockout_h(1,:); blockout_h(2:end,:)/2; flip(conj(blockout_h(2:end,:)),1)/2];
        blockout_p = [blockout_p(1,:); blockout_p(2:end,:)/2; flip(conj(blockout_p(2:end,:)),1)/2];
        
        % Inverse fft
        %Store 3 blocks for overlap add
        signal_out_h = cat(2, signal_out_h(:,3:end), sum(win).*ifft(blockout_h,config.window_length,1));
        signal_out_p = cat(2, signal_out_h(:,3:end), sum(win).*ifft(blockout_p,config.window_length,1));    


        % signal_out = ifft()

        % Create output as specified in config
        % genreate every second loop a block in time domain
        if mod(count_OA,2)==0
            if config.playback == 1
                signal_out = overlapadd(signal_out_h,numChannels);
                aplayback(signal_out);
            elseif config.playback == 2
                signal_out = overlapadd(signal_out_p,numChannels);
                aplayback(signal_out);
            elseif config.playback == 3
                aplayback(buffered_signal);
            end
        end
        count_OA = count_OA + 1;
        % signal_hpss_h(count,:) = signal_out_h;
        % signal_hpss_p(count,:) = signal_out_p;
        % signal_hpss(count,:) = signal; 
        if isa(signal_in,"audioDeviceReader") || isa(signal_in,"dsp.AudioFileReader")
            
        else
            count = count + config.window_length;
        end
        
    end
    if config.Create_wav == 1
        audiowrite(["through_",outputFileName],signal_hpss,Fs)
        audiowrite(["harm_",outputFileName],signal_hpss_h,Fs)
        audiowrite(["perc_",outputFileName],signal_hpss_p,Fs)
    end
