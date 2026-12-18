function results = test_peer_monitor(mode)
% Shared MIL/SIL regression tests for PeerMonitor.

if nargin == 0
    mode = 'MIL';
end

mode = validatestring(mode, {'MIL', 'SIL'});

switch mode
    case 'MIL'
        simulationMode = 'normal';

    case 'SIL'
        simulationMode = 'Software-in-the-Loop (SIL)';
end
% Repeatable MIL tests for the real PeerMonitor model (Review 02).
% No persistent model, dictionary or firmware edits. Local time is injected.
% Revision 2: explicitly discrete root inputs and full first error diagnostics.
proj = currentProject;
root = proj.RootFolder;
mdl = 'PeerMonitor';
load_system(fullfile(root,'Models',[mdl '.slx']));
assert(strcmp(get_param(mdl,'DataDictionary'),'RoverCommon.sldd'), ...
    'Check the linked dictionary before running these tests.');
dd = Simulink.data.dictionary.open(fullfile(root,'RoverCommon.sldd'));
u0 = Simulink.Bus.createMATLABStruct('PeerMonitorInput',[],1,dd);
c0 = Simulink.Bus.createMATLABStruct('PeerMonitorConfig',[],1,dd);
c0.heartbeatPeriodMs = uint32(100);
c0.jitterMarginMs = uint32(20);
c0.startupTimeoutMs = uint32(300);
c0.suspectedThreshold = uint32(2);
c0.unavailableThreshold = uint32(4);

% Each row is one invocation. Columns:
% nowMs, RX time (-1 = no accepted HB), sequence gap,
% expected availability (0 UNKNOWN, 1 REACHABLE, 2 SUSPECTED, 3 UNAVAILABLE),
% hasHeartbeat, lastHeartbeatTimeMs, consecutiveMisses, totalMisses, sequenceGapCount.
% Expected outputs are explicitly specified, not computed with the DUT algorithm.
sc = struct('name',{},'rows',{},'config',{});
sc(end+1) = scenario('T01 startup and recovery',c0,[
    0 -1 0 0 0 0 0 0 0;
    299 -1 0 0 0 0 0 0 0;
    300 -1 0 3 0 0 0 0 0;
    301 -1 0 3 0 0 0 0 0;
    310 310 0 1 1 310 0 0 0]);
sc(end+1) = scenario('T02 T03 T05 boundaries and recovery',c0,[
    0 -1 0 0 0 0 0 0 0;
    10 10 0 1 1 10 0 0 0;
    129 -1 0 1 1 10 0 0 0;
    130 -1 0 1 1 10 1 1 0;
    130 -1 0 1 1 10 1 1 0;
    229 -1 0 1 1 10 1 1 0;
    230 -1 0 2 1 10 2 2 0;
    330 -1 0 2 1 10 3 3 0;
    429 -1 0 2 1 10 3 3 0;
    430 -1 0 3 1 10 4 4 0;
    450 450 2 1 1 450 0 4 2;
    570 -1 0 1 1 450 1 5 2]);
sc(end+1) = scenario('T04 delayed processing',c0,[
    0 -1 0 0 0 0 0 0 0;
    10 10 0 1 1 10 0 0 0;
    310 260 1 1 1 260 0 2 1;
    380 -1 0 1 1 260 1 3 1;
    780 -1 0 3 1 260 5 7 1;
    900 780 0 1 1 780 1 8 1]);
sc(end+1) = scenario('T06 direct state transitions',c0,[
    0 -1 0 0 0 0 0 0 0;
    300 10 0 2 1 10 2 2 0;
    500 -1 0 3 1 10 4 4 0;
    800 520 0 2 1 520 2 6 0;
    801 801 0 1 1 801 0 6 0;
    1300 -1 0 3 1 801 4 10 0]);
sc(end+1) = scenario('T06b first heartbeat already overdue',c0,[
    0 -1 0 0 0 0 0 0 0;
    500 10 0 3 1 10 4 4 0]);
sc(end+1) = scenario('T07 timestamp wrap',c0,[
    4294967290 -1 0 0 0 0 0 0 0;
    4294967294 4294967294 0 1 1 4294967294 0 0 0;
    4 -1 0 1 1 4294967294 0 0 0;
    118 -1 0 1 1 4294967294 1 1 0;
    218 -1 0 2 1 4294967294 2 2 0;
    418 -1 0 3 1 4294967294 4 4 0;
    420 420 0 1 1 420 0 4 0]);
bad = c0; bad.heartbeatPeriodMs = uint32(0);
sc(end+1) = scenario('T08 invalid configuration',bad,[
    0 -1 0 3 0 0 0 0 0;
    10 10 0 3 0 0 0 0 0]);
sc(end+1) = scenario('T09a backward time',c0,[
    100 -1 0 0 0 0 0 0 0;
    110 110 0 1 1 110 0 0 0;
    109 -1 0 3 1 110 0 0 0;
    120 120 0 3 1 110 0 0 0]);
sc(end+1) = scenario('T09b future RX',c0,[
    0 -1 0 0 0 0 0 0 0;
    10 10 0 1 1 10 0 0 0;
    20 21 5 3 1 10 0 0 0]);
sc(end+1) = scenario('T09c RX before processed time',c0,[
    0 -1 0 0 0 0 0 0 0;
    10 10 0 1 1 10 0 0 0;
    20 -1 0 1 1 10 0 0 0;
    30 19 5 3 1 10 0 0 0]);
sc(end+1) = scenario('T09d ambiguous half range',c0,[
    0 -1 0 0 0 0 0 0 0;
    2147483648 -1 0 3 0 0 0 0 0]);
fast = c0; fast.heartbeatPeriodMs = uint32(1); fast.jitterMarginMs = uint32(0);
sc(end+1) = scenario('T10 saturation and no revival',fast,[
    0 -1 0 0 0 0 0 0 0;
    1 1 0 1 1 1 0 0 0;
    2147483648 -1 0 3 1 1 2147483647 2147483647 0;
    4294967295 -1 0 3 1 1 4294967294 4294967294 0;
    0 -1 0 3 1 1 4294967295 4294967295 0;
    1 -1 0 3 1 1 4294967295 4294967295 0;
    2 2 0 1 1 2 0 4294967295 0;
    3 -1 0 1 1 2 1 4294967295 0]);

% Model update is a prerequisite; it must not be inferred from a diagram.
set_param(mdl,'SimulationCommand','update');
fields = {'availability','hasHeartbeat','lastHeartbeatTimeMs', ...
    'consecutiveMisses','totalMisses','sequenceGapCount'};
reportedException = false;
results = table(strings(numel(sc),1),false(numel(sc),1), ...
    zeros(numel(sc),1),strings(numel(sc),1), ...
    'VariableNames',{'Scenario','Passed','Checks','Details'});
for k = 1:numel(sc)
    results.Scenario(k) = string(sc(k).name);
    try
        [checks, detail] = runScenario( ...
            mdl,u0,sc(k),fields,simulationMode);
        results.Checks(k) = checks;
        results.Passed(k) = strlength(detail)==0;
        results.Details(k) = detail;
    catch ME
        results.Details(k) = string(ME.message);
        if ~reportedException
            fprintf(2,'\nFirst simulation exception (full report):\n%s\n', ...
                getReport(ME,'extended','hyperlinks','off'));
            reportedException = true;
        end
    end
    if results.Passed(k)
        fprintf('PASS %s (%d checks)\n',sc(k).name,results.Checks(k));
    else
        fprintf('FAIL %s: %s\n',sc(k).name,results.Details(k));
    end
end
disp(results);

fprintf('\n%s: %d/%d scenarios passed.\n', ...
    mode, nnz(results.Passed), height(results));

fprintf('Total checks: %d\n', sum(results.Checks));

if all(results.Passed)
    fprintf('All %s scenarios passed.\n', mode);
else
    fprintf('Review failing %s scenarios.\n', mode);
end
end

function s = scenario(name,config,rows)
s = struct('name',name,'rows',rows,'config',config);
end

function [checks,detail] = runScenario( ...
    mdl,u0,s,fields,simulationMode)
a = s.rows;
n = size(a,1);
% Simulation time is independent of the injected local millisecond clock.
t = (0:n-1)' * 0.01;
u = repmat(u0,n,1);
for j = 1:n
    u(j).nowMs = uint32(a(j,1));
    u(j).heartbeatAccepted = a(j,2)>=0;
    u(j).heartbeatRxTimeMs = uint32(max(0,a(j,2)));
    u(j).sequenceGap = uint8(a(j,3));
    % Non-default payload proves that the accepted HB is actually copied.
    u(j).heartbeat.reportedMode = SystemMode.NOMINAL;
    u(j).heartbeat.reportedHealth = PeerReportedHealth.HEALTHY;
    u(j).heartbeat.assessedFaults = uint16(1);
    u(j).heartbeat.suspectedFaults = uint16(0);
    u(j).heartbeat.confirmedFaults = uint16(0);
end
cfg = repmat(s.config,n,1);
ds = Simulink.SimulationData.Dataset;
ds = ds.addElement(toBusSeries(u,t),'input');
ds = ds.addElement(toBusSeries(cfg,t),'config');
in = Simulink.SimulationInput(mdl);
in = in.setExternalInput(ds);
% Use sample-and-hold for all bus leaves, including enums and counters.
% SimulationInput overrides these settings for this run only.
in = in.setBlockParameter([mdl '/input'], ...
    'Interpolate', 'off');

in = in.setBlockParameter([mdl '/input'], ...
    'SampleTime', '0.01');

in = in.setBlockParameter([mdl '/config'], ...
    'Interpolate', 'off');

in = in.setBlockParameter([mdl '/config'], ...
    'SampleTime', '0.01');
in = in.setModelParameter('StartTime','0','StopTime',sprintf('%.17g',t(end)), ...
    'SolverType','Fixed-step','Solver','FixedStepDiscrete','FixedStep','0.01', ...
    'SaveOutput','on','OutputSaveName','pmOut','SaveFormat','Dataset', ...
    'DatasetSignalFormat','timeseries','ReturnWorkspaceOutputs','on', ...
    'SignalLogging','off','SaveTime','off','LoadInitialState','off', ...
    'SimulationMode',simulationMode);
out = sim(in);
logged = out.get('pmOut');
assert(logged.numElements == 1,'Expected a single root output bus.');
sig = logged.getElement(1);
y = sig.Values;
actual = zeros(n,numel(fields));
for j = 1:numel(fields)
    actual(:,j) = readSeries(y.(fields{j}),t);
end
expected = a(:,4:9);
[r,c] = find(actual~=expected,1,'first');
checks = numel(expected);
detail = "";
if ~isempty(r)
    detail = sprintf('row %d, nowMs %.0f, %s: expected %.0f, got %.0f', ...
        r,a(r,1),fields{c},expected(r,c),actual(r,c));
    return;
end
% Validate retained heartbeat payload on every row where hasHeartbeat is true.
mask = logical(a(:,5));
payloadFields = {'reportedMode','reportedHealth','assessedFaults', ...
    'suspectedFaults','confirmedFaults'};
payloadExpected = [double(SystemMode.NOMINAL),double(PeerReportedHealth.HEALTHY),1,0,0];
for j = 1:numel(payloadFields)
    vals = readSeries(y.lastHeartbeat.(payloadFields{j}),t);
    bad = find(mask & vals~=payloadExpected(j),1);
    checks = checks + nnz(mask);
    if ~isempty(bad)
        detail = sprintf('row %d: lastHeartbeat.%s mismatch',bad,payloadFields{j});
        return;
    end
end
end

function bus = toBusSeries(samples,t)
% Convert scalar bus leaves into correctly typed timeseries recursively.
bus = struct();
fields = fieldnames(samples);
for j = 1:numel(fields)
    name = fields{j};
    if isstruct(samples(1).(name))
        children = [samples.(name)];
        bus.(name) = toBusSeries(children(:),t);
    else
        values = reshape([samples.(name)],[],1);
        assert(numel(values)==numel(t),'Unexpected nonscalar bus leaf: %s',name);
        ts = timeseries(values,t);
        ts = setinterpmethod(ts,'zoh');
        assert(strcmp(class(ts.Data),class(values)), ...
            'Timeseries changed type of bus leaf %s: %s to %s', ...
            name,class(values),class(ts.Data));
        bus.(name) = ts;
    end
end
end

function x = readSeries(ts,t)
assert(isa(ts,'timeseries'),'Expected a timeseries output leaf.');
assert(numel(ts.Time)==numel(t) && all(abs(ts.Time(:)-t(:))<1e-8), ...
    'Unexpected output sample times. Check chart and root port sample rates.');
x = double(reshape(ts.Data,[],1));
assert(numel(x)==numel(t),'Unexpected nonscalar output leaf.');
end
