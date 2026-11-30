
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3641.2 | 0.0853279 | 928.341ms | 7932 | 4890 | 15366.2 | 2077.49 | 0.0351336 | 1.42992 | 5.84733 | 1.11838 | 0.000640464 | 3.07831e-05 | 1.31228e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3089.47 | 0.0415943 | 970.116ms | 7932 | 320 | 331.906 | 2448.49 | 0.167297 | 1.69553 | 6.93243 | 1.12254 | 0.00065833 | 1.5759e-05 | 3.93974e-06 | 2(Loss) | true |
| simdjson (reflection) | 2739.85 | 0.175913 | 1000.5ms | 7932 | 640 | 15097 | 2760.93 | 0.00147145 | 1.90239 | 7.86359 | 1.08976 | 0.000541517 | 1.61529e-05 | 9.84934e-07 | 3(Loss) | true |
| Glaze | 2358.81 | 0.108523 | 1043.15ms | 7932 | 640 | 7751.82 | 3206.94 | 0.163976 | 2.20398 | 8.51273 | 1.65809 | 0.00196632 | 2.44264e-05 | 2.9548e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2158.65 | 0.399741 | 1072.53ms | 7932 | 80 | 15698.1 | 3504.29 | 0.0303292 | 2.36556 | 9.29614 | 1.52395 | 0.000877774 | 2.83661e-05 | 0 | 5(Loss) | true |
