
----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23806.9 | 0.137979 | 379.653ms | 94370 | 4890 | 133044 | 3780.34 | 0.0580863 | 0.103258 | 1(Win) | true |
| Glaze | 5682.8 | 0.0656366 | 1586.32ms | 94370 | 4890 | 528378 | 15837 | 0.207729 | 0.434929 | 2(Loss) | true |
| simdjson (reflection) | 569.463 | 0.0684717 | 8101.14ms | 94370 | 1280 | 1.49889e+07 | 158041 | 0.00159475 | 4.34667 | 3(Loss) | true |
