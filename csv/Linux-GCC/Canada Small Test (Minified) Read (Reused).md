
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1098.04 | 0.0529738 | 1206.93ms | 4630 | 1280 | 5808.39 | 4021.26 | 0.0398116 | 4.73628 | 22.6428 | 4.73672 | 0.00132121 | 2.8179e-05 | 3.7122e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 956.862 | 0.033175 | 1277.15ms | 4630 | 320 | 749.957 | 4614.57 | 0.0617227 | 5.43301 | 25.3227 | 5.08639 | 0.00254927 | 2.69978e-05 | 0 | 2(Loss) | true |
| Glaze | 869.942 | 0.123155 | 1323.1ms | 4630 | 80 | 3125.9 | 5075.64 | 0.204236 | 5.97165 | 25.4538 | 4.68834 | 0.00512689 | 0.000140389 | 9.9892e-05 | 3(Loss) | true |
| simdjson (reflection) | 867.031 | 0.0818019 | 1328.03ms | 4630 | 320 | 5553.53 | 5092.68 | 0.0203682 | 5.98697 | 24.9972 | 4.50432 | 0.00656317 | 2.83477e-05 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 761.001 | 0.0599149 | 1407.33ms | 4630 | 160 | 1933.67 | 5802.24 | 0.174482 | 6.81871 | 27.8544 | 5.27127 | 0.00432235 | 6.47948e-05 | 2.02484e-05 | 5(Loss) | true |
