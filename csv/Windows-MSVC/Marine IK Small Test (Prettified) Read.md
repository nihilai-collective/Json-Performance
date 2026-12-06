
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1326.74 | 0.382317 | 1320.44ms | 18245 | 640 | 1.60895e+06 | 13114.7 | 0.270906 | 1.86131 | 1(Win) | true |
| Jsonifier | 1209.41 | 0.236932 | 1464.69ms | 18245 | 2560 | 2.97459e+06 | 14387 | 0.138936 | 2.04249 | 2(Loss) | true |
| simdjson (ondemand) | 659.226 | 0.13686 | 2646.1ms | 18245 | 4890 | 6.38085e+06 | 26394.3 | 0.0642052 | 3.75094 | 3(Loss) | true |
| Glaze | 520.312 | 0.185765 | 3434.68ms | 18245 | 1280 | 4.93969e+06 | 33441.1 | 0.136248 | 4.75411 | 4(Loss) | true |
