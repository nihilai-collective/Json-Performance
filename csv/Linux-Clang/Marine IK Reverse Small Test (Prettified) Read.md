
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2491.5 | 0.0996048 | 697.572ms | 18245 | 40 | 1935.46 | 6983.65 | 0.372575 | 0.9898 | 1(Win) | true |
| Jsonifier | 2017.7 | 0.232611 | 910.506ms | 18245 | 1280 | 515044 | 8623.58 | 0.114064 | 1.22324 | 2(Loss) | true |
| simdjson (ondemand) | 1952.22 | 0.0833594 | 932.433ms | 18245 | 30 | 1656.01 | 8912.83 | 0.229105 | 1.26462 | 3(Loss) | true |
| Glaze | 1715.53 | 0.0613575 | 1032.5ms | 18245 | 40 | 1549.13 | 10142.5 | 0.0183256 | 1.43933 | 4(Loss) | true |
