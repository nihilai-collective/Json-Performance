
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3056.46 | 0.0826853 | 840.643ms | 3808 | 160 | 154.43 | 1188.17 | 0.496713 | 1.74294 | 5.27363 | 0.889181 | 0.000262605 | 1.64128e-05 | 0 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 2541.53 | 0.0738754 | 860.242ms | 3808 | 4890 | 5448.93 | 1428.9 | 0.167237 | 2.08335 | 7.34244 | 1.0021 | 0.000272164 | 6.89003e-05 | 3.0503e-05 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2540.78 | 0.0361651 | 861.707ms | 3808 | 4890 | 1306.62 | 1429.32 | 0.076106 | 2.08149 | 6.90573 | 0.972689 | 0.00105273 | 3.63566e-05 | 1.07405e-05 | 2(Tie) | true |
| Glaze | 2378.69 | 0.0588737 | 867.402ms | 3808 | 2560 | 2068.24 | 1526.72 | 0.0286389 | 2.22051 | 8.4073 | 1.52153 | 0.000332462 | 4.81101e-05 | 2.40037e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1772.24 | 0.0829357 | 921.914ms | 3808 | 160 | 462.116 | 2049.15 | 0.00122 | 2.96668 | 9.45404 | 1.84296 | 0.000262605 | 7.87815e-05 | 1.96954e-05 | 5(Loss) | true |
