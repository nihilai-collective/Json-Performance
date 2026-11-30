
----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15153.3 | 0.671074 | 387.24ms | 58581 | 640 | 391759 | 3686.8 | 0.075889 | 1(Win) | true |
| simdjson (reflection) | 11227.3 | 0.619664 | 510.173ms | 58581 | 80 | 76061.2 | 4976 | 0.448143 | 2(Loss) | true |
| Glaze | 3685.29 | 0.141969 | 1639ms | 58581 | 2560 | 1.18576e+06 | 15159.5 | 0.120571 | 3(Loss) | true |
