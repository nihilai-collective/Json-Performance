
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4531.56 | 0.997389 | 83.3221ms | 3808 | 2560 | 163556 | 801.4 | 0.224104 | 1(Win) | true |
| simdjson (reflection) | 4390.73 | 0.674462 | 85.994ms | 3808 | 4890 | 152176 | 827.105 | 0.145915 | 2(Loss) | true |
| simdjson (ondemand) | 4305.43 | 0.657985 | 87.1171ms | 3808 | 4890 | 150627 | 843.491 | 0.249384 | 3(Loss) | true |
| Jsonifier | 3837.27 | 1.08673 | 88.832ms | 3808 | 1280 | 135396 | 946.4 | 2.47321 | 4(Loss) | true |
| Glaze | 3164.36 | 0.479196 | 118.503ms | 3808 | 4890 | 147896 | 1147.65 | 0.600877 | 5(Loss) | true |
