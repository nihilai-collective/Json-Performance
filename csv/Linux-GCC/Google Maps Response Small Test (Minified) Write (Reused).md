
----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12165.7 | 0.0982709 | 748.412ms | 4390 | 640 | 73.1952 | 344.133 | 0.0394859 | 0.471785 | 1.8959 | 0.224374 | 0.00022779 | 1.24573e-05 | 1.06777e-06 | 1(Win) | true |
| simdjson (reflection) | 9113.13 | 0.0759573 | 762.773ms | 4390 | 1280 | 155.863 | 459.406 | 0.133502 | 0.613369 | 2.34487 | 0.348975 | 0.00022779 | 2.7584e-05 | 1.3881e-05 | 2(Loss) | true |
| Glaze | 4187.36 | 0.417 | 816.375ms | 4390 | 320 | 5562.5 | 999.825 | 0.415837 | 1.29816 | 4.36743 | 0.663098 | 0.000229926 | 2.42027e-05 | 2.84738e-06 | 3(Loss) | true |
