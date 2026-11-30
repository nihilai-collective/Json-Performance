
----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14606.3 | 0.52889 | 696.331ms | 94370 | 160 | 169917 | 6161.6 | 0.644995 | 1(Win) | true |
| Glaze | 2662.8 | 0.236674 | 3568.63ms | 94370 | 640 | 4.09519e+06 | 33798.4 | 0.31342 | 2(Loss) | true |
| simdjson (reflection) | 282.491 | 0.340101 | 7709.62ms | 94370 | 640 | 7.51368e+08 | 318588 | 1.73213 | 3(Loss) | true |
