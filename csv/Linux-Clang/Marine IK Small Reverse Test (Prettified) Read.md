
----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1385.67 | 0.0382954 | 1986.76ms | 18245 | 2560 | 59197.7 | 12557 | 0.0956315 | 3.70306 | 16.245 | 3.4333 | 0.00360831 | 1.70423e-05 | 5.93056e-06 | 1(Win) | true |
| simdjson (ondemand) | 899.42 | 0.0216023 | 2664.24ms | 18245 | 4890 | 85402.9 | 19345.6 | 0.0487963 | 5.68221 | 27.9184 | 5.46484 | 0.00473485 | 6.06155e-05 | 3.14398e-05 | 2(Loss) | true |
