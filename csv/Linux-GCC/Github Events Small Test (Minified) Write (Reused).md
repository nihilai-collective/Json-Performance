
----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12877.6 | 0.12674 | 17.2614ms | 1996 | 640 | 22.4626 | 147.817 | 0.104538 | 0.156685 | 1(Win) | true |
| simdjson (reflection) | 12115 | 0.062218 | 18.3891ms | 1996 | 2560 | 24.465 | 157.122 | 0.0611962 | 0.169605 | 2(Loss) | true |
| Glaze | 6429.94 | 0.0576852 | 32.5724ms | 1996 | 1280 | 37.3289 | 296.042 | 0.194378 | 0.348971 | 3(Loss) | true |
