
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3347.02 | 0.0691638 | 939.758ms | 6701 | 320 | 558.047 | 1909.33 | 0.135046 | 1.54406 | 5.94225 | 1.05223 | 0.000677138 | 1.58558e-05 | 4.66348e-07 | 1(Win) | true |
| Jsonifier (two-stage) | 2748.8 | 0.102954 | 982.098ms | 6701 | 80 | 458.323 | 2324.86 | 0.0220492 | 1.90736 | 7.93106 | 1.16296 | 0.000542829 | 5.2231e-05 | 3.73079e-06 | 2(Loss) | true |
| Glaze | 2675.65 | 0.0718797 | 987.254ms | 6701 | 320 | 943.153 | 2388.42 | 0.0653318 | 1.9544 | 8.42934 | 1.64632 | 0.00108986 | 2.70482e-05 | 7.92792e-06 | 3(Loss) | true |
| simdjson (reflection) | 2421.54 | 0.0778929 | 1016.46ms | 6701 | 2560 | 10817.6 | 2639.05 | 0.013886 | 2.14651 | 8.71497 | 1.33488 | 0.000554197 | 6.7912e-05 | 2.87387e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2126.62 | 0.145786 | 1051.16ms | 6701 | 320 | 6141.61 | 3005.04 | 0.137145 | 2.44966 | 8.95583 | 1.56992 | 0.00147506 | 4.05723e-05 | 1.86539e-06 | 5(Loss) | true |
