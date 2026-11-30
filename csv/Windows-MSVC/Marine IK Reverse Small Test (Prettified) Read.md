
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1644.93 | 0.0920851 | 1060.63ms | 18245 | 4890 | 463962 | 10577.9 | 0.0221409 | 1.84319 | 1(Win) | true |
| Jsonifier | 1374.03 | 0.122591 | 1263.65ms | 18245 | 30 | 7229.89 | 12663.3 | 0 | 2.20607 | 2(Loss) | true |
| Glaze | 969.689 | 0.0724257 | 1796.57ms | 18245 | 4890 | 825880 | 17943.7 | 0.152321 | 3.13025 | 3(Loss) | true |
| simdjson (ondemand) | 616.673 | 0.0666157 | 2825.21ms | 18245 | 4890 | 1.72759e+06 | 28215.6 | 0.433252 | 4.92366 | 4(Loss) | true |
