
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3299.49 | 0.0686085 | 742.49ms | 25388 | 40 | 1013.87 | 7338.07 | 0.258142 | 0.747569 | 1(Win) | true |
| Jsonifier (two-stage) | 3177.26 | 0.0975281 | 765.489ms | 25388 | 4890 | 270097 | 7620.36 | 0.0895083 | 0.776515 | 2(Loss) | true |
| simdjson (reflection) | 2965.33 | 0.144174 | 823.871ms | 25388 | 30 | 4157.24 | 8165 | 0.215904 | 0.832187 | 3(Loss) | true |
| Glaze | 2546.65 | 0.122736 | 955.739ms | 25388 | 4890 | 665840 | 9507.33 | 0.085643 | 0.969561 | 4(Loss) | true |
| simdjson (ondemand) | 2457.43 | 0.0898911 | 994.635ms | 25388 | 30 | 2353.15 | 9852.53 | 0.0680491 | 1.00488 | 5(Loss) | true |
