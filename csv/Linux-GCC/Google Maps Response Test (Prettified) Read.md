
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3067.28 | 0.0819278 | 802.145ms | 25388 | 40 | 1672.91 | 7893.6 | 0.424074 | 0.804176 | 1(Win) | true |
| Jsonifier | 2981.26 | 0.121814 | 838.687ms | 25388 | 40 | 3914.8 | 8121.35 | 0.0285175 | 0.827805 | 2(Loss) | true |
| simdjson (reflection) | 2816.97 | 0.108823 | 865.54ms | 25388 | 4890 | 427800 | 8595.02 | 0.166354 | 0.876074 | 3(Loss) | true |
| Glaze | 2491.52 | 0.0735167 | 1005.09ms | 25388 | 30 | 1531.17 | 9717.73 | 0.224147 | 0.990851 | 4(Loss) | true |
| simdjson (ondemand) | 2337.05 | 0.111311 | 1086.59ms | 25388 | 2560 | 340433 | 10360 | 0.530524 | 1.05658 | 5(Loss) | true |
