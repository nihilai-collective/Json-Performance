
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2890.69 | 0.123851 | 78.0638ms | 2158 | 80 | 62.2 | 711.95 | 0.165313 | 0.823314 | 1(Win) | true |
| Jsonifier (two-stage) | 2670.01 | 0.108947 | 85.7045ms | 2158 | 160 | 112.831 | 770.794 | 0.367582 | 0.892516 | 2(Loss) | true |
| simdjson (reflection) | 2603.7 | 0.231731 | 88.3452ms | 2158 | 40 | 134.199 | 790.425 | 0.239897 | 0.918918 | 3(Loss) | true |
| Glaze | 2477.86 | 0.216048 | 91.4786ms | 2158 | 30 | 96.5989 | 830.567 | 0.0763114 | 0.967825 | 4(Loss) | true |
| simdjson (ondemand) | 1740.61 | 0.120232 | 126.26ms | 2158 | 160 | 323.339 | 1182.36 | 0.102654 | 1.38942 | 5(Loss) | true |
