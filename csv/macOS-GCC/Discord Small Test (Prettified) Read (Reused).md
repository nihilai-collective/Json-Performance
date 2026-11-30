
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2433.67 | 0.387979 | 320.94ms | 6701 | 2560 | 265713 | 2625.9 | 0.767138 | 1(Win) | true |
| Jsonifier (two-stage) | 2093.86 | 0.322733 | 348.986ms | 6701 | 4890 | 474440 | 3052.05 | 0.264586 | 2(Loss) | true |
| Glaze | 2061.54 | 0.241123 | 363.049ms | 6701 | 4890 | 273202 | 3099.9 | 0.0321366 | 3(Loss) | true |
| simdjson (ondemand) | 1484.52 | 0.493494 | 505.296ms | 6701 | 640 | 288835 | 4304.8 | 0.49926 | 4(Loss) | true |
| simdjson (reflection) | 1462.51 | 0.488244 | 462.296ms | 6701 | 1280 | 582597 | 4369.6 | 0.627672 | 5(Loss) | true |
