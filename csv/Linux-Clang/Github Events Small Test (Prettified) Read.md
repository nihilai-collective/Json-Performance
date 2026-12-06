
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2527.2 | 0.0998686 | 83.5885ms | 2158 | 80 | 52.9139 | 814.35 | 0.11064 | 0.946513 | 1(Win) | true |
| Jsonifier (two-stage) | 2414.11 | 0.351655 | 91.0582ms | 2158 | 40 | 359.487 | 852.5 | 0.0156378 | 0.99393 | 2(Loss) | true |
| Glaze | 2097.49 | 0.0751841 | 101.572ms | 2158 | 160 | 87.0715 | 981.188 | 0.11961 | 1.14896 | 3(Loss) | true |
| simdjson (ondemand) | 1705.57 | 0.0619084 | 122.689ms | 2158 | 160 | 89.2855 | 1206.65 | 0.143162 | 1.41752 | 4(Loss) | true |
