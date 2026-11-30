
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 2219.14 | 0.629741 | 123.259ms | 2158 | 2560 | 87316.9 | 927.4 | 0.542064 | 1(Win) | true |
| Jsonifier | 2061.33 | 1.23176 | 131.292ms | 2158 | 40 | 6049.48 | 998.4 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1997.31 | 0.506049 | 142.887ms | 2158 | 1280 | 34802.2 | 1030.4 | 0.743058 | 3(Loss) | true |
| simdjson (ondemand) | 1666.03 | 0.753189 | 146.394ms | 2158 | 4890 | 423308 | 1235.29 | 1.37806 | 4(Loss) | true |
| simdjson (reflection) | 1454.64 | 1.40893 | 161.078ms | 2158 | 640 | 254303 | 1414.8 | 1.20112 | 5(Loss) | true |
