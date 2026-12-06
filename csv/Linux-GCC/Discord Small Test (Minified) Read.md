
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1581.46 | 0.0630924 | 1011.92ms | 4857 | 320 | 1092.76 | 2928.93 | 0.137718 | 3.31098 | 13.3039 | 2.50937 | 0.000695517 | 3.15267e-05 | 3.21701e-06 | 1(Win) | true |
| simdjson (ondemand) | 1349.13 | 0.138321 | 1057.95ms | 4857 | 40 | 902.122 | 3433.32 | 0.39647 | 3.79277 | 14.5256 | 2.60881 | 0.00201256 | 1.02944e-05 | 0 | 2(Loss) | true |
