% HPSS according to
% https://www.mathworks.com/help/audio/ug/time-frequency-masking-for-harmonic-percussive-source-separation.html
function [signal_hpss_h, signal_hpss_p] = hpss_blocked(signal_in,Fs,config_name,options)
    arguments
        signal_in
        Fs (1,1) double
        config_name (1,1) string
        % Maximum default play length set to 4 minutes
        options.playLengthInSeconds (1,1) double = 240;
        options.outputFileName (1,1) string = "signal_hpss.wav"
    end
    % GUI
    guiHandels = createGUI(Fs);
    drawnow

    % Get number of input channels
    sigsz = signal_in();
    numChannels = size(sigsz,2); % 2; % signal_in.NumChannels;

    % Get configuration parameters
    config = get_config(config_name);

    % Define length of fft if not stated in config
    if exist('config.fft_length','var')
        fft_length = config.fft_length;
    else
        fft_length = 2^nextpow2(config.window_length + 1);
    end
    
    % Calculate the number of blocks needed to get 200 ms (as suggested in [1]) 
    NBlocks = ceil(Fs*0.2/config.window_length);
    blocksize = fft_length/2 + 1;

    % Initialize all blocks to 0
    blocks = zeros(blocksize,NBlocks);
    p_mask = zeros(blocksize,NBlocks);
    blockout_blend = zeros(fft_length+1,numChannels);

    signal_out = zeros(fft_length,numChannels*3);

    % Overlap add counter
    count_OA = 1;
    % Create Pychomatrix
    [pfmatrix,t0] = psychomat(config.time_ratio,config.frequ_ratio,config.ps_length,fft_length,Fs);

    % Initialze bandbass
    Gbp = zeros(blocksize,1);
    Bins = 1:blocksize;

    % Initialize count for output signal and input and output buffers
    count = 1;
    buffered_signal = zeros(fft_length,numChannels);

    % Keep the number of blocks in memory for psycho delay
    blocknew = zeros(fft_length/2+1,numChannels*t0);

    signal_out_blend = zeros(fft_length,numChannels*3);

    signal_hpss_h = zeros(options.playLengthInSeconds*Fs,numChannels);
    signal_hpss_p = zeros(options.playLengthInSeconds*Fs,numChannels);
    signal_hpss = zeros(options.playLengthInSeconds*Fs,numChannels);

    % Get windowfunction from config
    winfun = str2func(config.window_type);
    win = winfun(fft_length,"periodic");
    
    % Set up playback to audio device
    aplayback = audioDeviceWriter("SampleRate",Fs,...
            "BufferSize",fft_length);
    
    % Alocations for Onset detection function
    odf_old = ones(5,1);
    odf = config.odf;
    odf_stream = zeros(500,1);
    figure(1)
    subplot('Position',[0.5,0.25,0.5,0.5])
    h=plot(1:500,odf_stream);
    ylim([0 1]);
    redflag = 0;
    
    win_scaler = sum(win);
    tic
    while toc <= options.playLengthInSeconds
        % Get signal from the streaming source
        
        signal = signal_in();
        
        buffered_signal = sigbuff(signal,buffered_signal,1);

        blocknew_temp = buffered_signal.*win; % get new block
        blocknew_temp = blocknew_temp * win_scaler;
        blocknew_temp = fft(blocknew_temp,fft_length,1)/sum(win); % fft
        
        blocknew_temp = blocknew_temp(1:fft_length/2+1,:); % one-sided
        blocknew_temp(2:end-1,:) = 2*blocknew_temp(2:end-1,:);

        blocknew = sigbuff(blocknew_temp,blocknew,2); %buffered because of the psycho delay
        
        % Add multichannel signals to monosignal to determine masks
        blocknew_mono =  sum(blocknew_temp,2);

        % Append new block to block list and cycle oldest block out
        blocks = sigbuff(blocknew_mono,blocks,2);

        % Calculation of the harmonic mask, by medianfiltering over all known
        % blocks
        magblocks_h = median(abs(blocks),2);
        
        % Calculation of the percussive mask, by medianfiltering over all
        % frequencies with specified frequency-filter-length
        fflis = round(config.frequencyFilterLength/(Fs/fft_length));
        magblocks_p = movmedian(abs(blocknew_mono),fflis,1);
        
        
        %Get Slider Values every 50th time and update plot
        if mod(count_OA,50) == 1
            %onset_reduction = get(guiHandels.slider1,'Value');
            alpha = get(guiHandels.slider2,'Value');
            min_f_hz = get(guiHandels.slider3,'Value');
            min_f =  round(exp(min_f_hz) * fft_length/2);
            blend_amp = get(guiHandels.slider1,'Value');
            if min_f == 0
                min_f = 1;
            end
            max_f_hz = get(guiHandels.slider4,'Value');
            max_f = round(exp(max_f_hz) * fft_length/2);
            % Create 5th order butterwoth bandpass
            Gtp = sqrt(1./(1+((Bins./max_f).^(2*5))));
            Ghp = sqrt(1./(1+((min_f./Bins).^(2*5))));
            Gbp = Ghp.*Gtp;
            if redflag
                set(h,'YData',odf_stream*blend_amp);
                set(h,'Color','r');
                redflag = 0;
            else
                set(h,'YData',odf_stream*blend_amp);
                set(h,'Color','b');               
            end
            blend_val = get(guiHandels.slider5,'Value');
            drawnow;
        end
        
        
        % Add both together to determine total magnitude in the bin
        magblocks_t = magblocks_p + magblocks_h;
        

        p_mask_new = magblocks_p > (magblocks_t.*config.Contribution_threshold);
        %spectral influence from sliders
        if guiHandels.checkbox4.Value == 1
            p_mask_new = p_mask_new.*Gbp';
        end        
        
        % ODF and Psychomask
        [odf,odf_old,~,~] = comphaseodf(angle(blocks),abs(blocks),odf_old,odf,fft_length);

        % Sensitivity
        
        odf_new = tanh(odf - 1);
        odf_new = sensitivity(odf_new,alpha);
        odf_stream = [odf_stream(2:end); odf_new];
        % odf_new = median(odf_stream(end-5:end));
        
        p_mask_new1 = p_mask_new.*odf_new;
        p_mask_psy = p_mask_new1;
        
        % Testpsy = [Testpsy psychofilt(p_mask,pfmatrix,t0)];
        if blend_val <= 0 %p
            p_mask_psy = 1/3 * (1 - blend_val^2 + blend_amp * blend_val^2 * p_mask_psy);
            [p_mask_psy, redflag] = Clipper(p_mask_psy);

            p_mask = cat(2,p_mask(:,2:end), p_mask_psy);
            p_mask_psy = psychofilt(p_mask,pfmatrix,0);
            

            
        else % h
            p_mask_psy =  1/3 * (1- blend_amp * blend_val^2 * p_mask_psy);
            [p_mask_psy, redflag] = Clipper(p_mask_psy);

            p_mask = cat(2,p_mask(:,2:end),p_mask_psy);
            p_mask_psy = psychofilt(p_mask,pfmatrix,1);
          
        end


        % blended signal
        % verheiraten mit psycho delay
        blockout_blend = blocknew(:,1:numChannels) .*p_mask_psy;


        % Mirror the signal again since the signal was set to one side
        % beforehand
        
        blockout_blend = [blockout_blend(1,:); blockout_blend(2:end,:)/2; flip(conj(blockout_blend(2:end,:)),1)/2];

        % Inverse fft
        % Store 1 blocks for overlap add
        signal_out_blend = cat(2, signal_out_blend(:,3:end),ifft(blockout_blend,fft_length,1,"symmetric"));    


        % signal_out = ifft()
        % Create output as specified GUI
        % genreate every second loop a block in time domain
        if mod(count_OA,2) == 0
            if guiHandels.checkbox3.Value == 1
                aplayback(buffered_signal);
            else
                signal_out = 3 * overlapadd(signal_out_blend,numChannels,config.overlap);
                
                aplayback(signal_out);   
            end
        end
        count_OA = count_OA + 1;
        % signal_hpss_h(count,:) = signal_out_h;
        % signal_hpss_p(count,:) = signal_out_p;
        % signal_hpss(count,:) = signal; 
        
    end
    if config.Create_wav == 1
        audiowrite(["through_",options.outputFileName],signal_hpss,Fs)
        audiowrite(["harm_",options.outputFileName],signal_hpss_h,Fs)
        audiowrite(["perc_",options.outputFileName],signal_hpss_p,Fs)
    end
end
