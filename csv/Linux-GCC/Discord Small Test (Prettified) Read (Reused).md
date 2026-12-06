
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2951.46 | 0.0500645 | 242.277ms | 6701 | 160 | 188.012 | 2165.22 | 0.474478 | 0.828275 | 1(Win) | true |
| Jsonifier (two-stage) | 2723.77 | 0.165252 | 256.727ms | 6701 | 4890 | 73508.5 | 2346.22 | 0.119802 | 0.898301 | 2(Loss) | true |
| simdjson (reflection) | 2402.37 | 0.0785789 | 291.205ms | 6701 | 80 | 349.544 | 2660.11 | 0.353202 | 1.02014 | 3(Loss) | true |
| Glaze | 2357.22 | 0.145546 | 298.015ms | 6701 | 4890 | 76135.8 | 2711.06 | 0.00414116 | 1.03977 | 4(Loss) | true |
| simdjson (ondemand) | 2028.35 | 0.182425 | 335.766ms | 6701 | 2560 | 84567.7 | 3150.63 | 0.353007 | 1.21007 | 5(Loss) | true |
