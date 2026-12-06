
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3188.62 | 0.0565803 | 59.123ms | 1691 | 320 | 26.2037 | 505.756 | 0.134881 | 0.734709 | 1(Win) | true |
| Jsonifier (two-stage) | 2516.57 | 0.131926 | 72.1907ms | 1691 | 320 | 228.707 | 640.819 | 0.256822 | 0.939721 | 2(Loss) | true |
| simdjson (reflection) | 2088.54 | 0.288718 | 85.3193ms | 1691 | 40 | 198.797 | 772.15 | 0.00215852 | 1.14352 | 3(Loss) | true |
| Glaze | 1797.39 | 0.0550037 | 98.1364ms | 1691 | 160 | 38.9679 | 897.225 | 0.0432074 | 1.33577 | 4(Loss) | true |
| simdjson (ondemand) | 1451.52 | 0.228111 | 119.139ms | 1691 | 2560 | 16442.6 | 1111.01 | 0.0529219 | 1.66405 | 5(Loss) | true |
