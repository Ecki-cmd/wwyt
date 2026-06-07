numBuffers = 3; % Setzen Sie die Anzahl der Puffer
numChannels = 1; % Setzen Sie die Anzahl der Kanäle
numSamples = 64;  % Setzen Sie die Anzahl der Samples

AudioBuffer = zeros(numChannels, numSamples * numBuffers); % Initialisierung des AudioBuffers

for i = 1:numBuffers
    for channel = 1:numChannels
        channelData = AudioBuffer(channel, :);

        for sample = 1:numSamples
            channelData(sample) = sin(0.25 * sample * i);
            % fprintf('%f\n', channelData((i-1)*numSamples + sample)); % Zum Anzeigen der Werte
        end
        window = hann(length(channelData),"periodic");
        
    end
end

