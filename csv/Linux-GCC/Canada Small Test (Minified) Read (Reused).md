
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1092.49 | 0.199254 | 473.813ms | 4630 | 2560 | 166029 | 4041.71 | 0.107986 | 2.2511 | 1(Win) | true |
| Jsonifier (two-stage) | 988.843 | 0.0530753 | 540.856ms | 4630 | 30 | 168.506 | 4465.33 | 0.00970345 | 2.48934 | 2(Loss) | true |
| Glaze | 872.304 | 0.526149 | 584.416ms | 4630 | 320 | 226983 | 5061.89 | 0.272005 | 2.82366 | 3(Loss) | true |
| simdjson (reflection) | 787.124 | 0.229698 | 651.325ms | 4630 | 640 | 106260 | 5609.68 | 0.196699 | 3.13029 | 4(Loss) | true |
| simdjson (ondemand) | 773.304 | 0.112165 | 652.522ms | 4630 | 30 | 1230.55 | 5709.93 | 0.250977 | 3.18605 | 5(Loss) | true |
