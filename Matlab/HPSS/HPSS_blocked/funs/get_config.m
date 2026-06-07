function configValues = get_config(filename)
    % open file
    fid = fopen(filename, 'r');
    
    % struct init
    configValues = struct();
    
    % test if data could be loaded
    if fid == -1
        error('Could not open selected file.');
    end
    
    % read lines till end of .txt-file
    while ~feof(fid)
        % read line out of file
        line = fgetl(fid);
        
        % test for commented lines and empty lines
        if isempty(line) || line(1) == '%'
            % ingnore those lines
            continue;
        end
        
        % split lines by "="-sign
        parts = strsplit(line, '=');

        % test for incomplete config arguments
        if numel(parts) == 2 && ~isempty(parts{2})
            % extract variable name and value
            varName = strtrim(parts{1});
            varValueStr = strtrim(parts{2});
            % test for double or string
            if ~isnan(str2double(varValueStr))
                varValue = str2double(varValueStr);
            else
                varValue = varValueStr;
            end
            % add specified name and value to struct
            configValues.(varName) = varValue;
        else
            % show warning for ignored lines
            warning('Ignored invalid line: %s', line);
        end
    end
    
    % close file
    fclose(fid);
end
