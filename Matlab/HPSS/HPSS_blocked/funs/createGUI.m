function h = createGUI(Fs)

    % Create a figure and set its size
    fig = figure('Name', 'Slider GUI', 'NumberTitle', 'off', 'Position', [100, 100, 400, 200]);

    % Create the first slider
    slider1 = uicontrol('Style', 'slider', 'Min', 0, 'Max', 5, 'Value', 1, ...
        'Units', 'normalized', 'Position', [0.07, 0.86, 0.15, 0.04], 'Callback', @sliderCallback);

    % Create a text label for the first slider
    label1 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position',[0.12, 0.75, 0.05, 0.1], 'String', 'Impact');
    % Create a text label to display the value of slider 1
    valueLabel1 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.16, 0.75, 0.05, 0.1], 'String', num2str(get(slider1, 'Value')));

    % Create the second slider
    slider2 = uicontrol('Style', 'slider', 'Min', -100, 'Max', 100, 'Value', 0, ...
        'Units', 'normalized', 'Position', [0.32, 0.86, 0.15, 0.04], 'Callback', @sliderCallback);

    % Create a text label for the second slider
    label2 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.35, 0.75, 0.05, 0.1], 'String', 'Sensitivity');
    % Create a text label to display the value of slider 2
    valueLabel2 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.39, 0.75, 0.05, 0.1], 'String', num2str(get(slider2, 'Value')));
    

    %set max f
    max_f = Fs * 0.5;
    
    % Create the third slider
    slider3 = uicontrol('Style', 'slider', 'Min', -7, 'Max', 0, 'Value', -7, ...
        'Units', 'normalized', 'Position', [0.57, 0.86, 0.15, 0.04], 'Callback', @sliderCallback);

    % Create a text label for the first slider
    label3 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.6, 0.75, 0.05, 0.1], 'String', 'min f');
    % Create a text label to display the value of slider 1
    valueLabel3 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.64, 0.75, 0.05, 0.1], 'String',  max_f * exp(get(slider3, 'Value')));

    
    
    % Create the forth slider
    slider4 = uicontrol('Style', 'slider', 'Min', -7, 'Max', 0, 'Value', 0, ...
        'Units', 'normalized', 'Position', [0.84, 0.86, 0.15, 0.04], 'Callback', @sliderCallback);

    % Create a text label for the forth slider
    label4 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.85, 0.75, 0.05, 0.1], 'String', 'max f');
    % Create a text label to display the value of slider 1
    valueLabel4 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.89, 0.75, 0.05, 0.1], 'String',  max_f * exp(get(slider4, 'Value')));

     
    % Create the fifth slider
    slider5 = uicontrol('Style', 'slider', 'Min', -1, 'Max', 1, 'Value', 0, ...
        'Units', 'normalized', 'Position', [0.1, 0.1, 0.15, 0.04], 'Callback', @sliderCallback);

    % Create a text label for the fifth slider
    label5 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.06, 0.02, 0.05, 0.1], 'String', 'p');
    label6 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.25, 0.02, 0.05, 0.1], 'String', 'h');
    % Create a text label to display the value of slider 5
    valueLabel5 = uicontrol('Style', 'text', 'Units', 'normalized', 'Position', [0.15, 0.001, 0.05, 0.1], 'String',get(slider5, 'Value'));
    
    
    % Store the handles in a struct
    % Create a checkbox
    checkbox3 = uicontrol('Style', 'checkbox', 'Units', 'normalized', 'Position', [0.1, 0.6, 0.4, 0.1], 'String', 'bypass', 'Value', 0);
    checkbox4 = uicontrol('Style', 'checkbox', 'Units', 'normalized', 'Position', [0.1, 0.7, 0.4, 0.1], 'String', 'Use spectral split?', 'Value', 1);
    
    h.fig = fig;
    h.slider1 = slider1;
    h.slider2 = slider2;
    h.slider3 = slider3;
    h.slider4 = slider4;
    h.slider5 = slider5;
    h.valueLabel1 = valueLabel1;
    h.valueLabel2 = valueLabel2;
    h.valueLabel3 = valueLabel3;
    h.valueLabel4 = valueLabel4;
    h.valueLabel5 = valueLabel5;
    h.checkbox3 = checkbox3;
    h.checkbox4 = checkbox4;

    % Function to be called when a slider is moved
    function sliderCallback(~, ~)
        % Update the value labels
        set(valueLabel1, 'String', num2str(get(slider1, 'Value')));
        set(valueLabel2, 'String', num2str(get(slider2, 'Value')));
        tmp_min_f = max_f * exp(get(slider3, 'Value'));
        set(valueLabel3, 'String', num2str(tmp_min_f));
        tmp_max_f = max_f * exp(get(slider4, 'Value'));
        set(valueLabel4, 'String', num2str(tmp_max_f));
        set(valueLabel5, 'String', num2str(get(slider5, 'Value')));
        %disp(get(drop1, 'Value'));
    end
end