
----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16491.8 | 0.153911 | 550.997ms | 94370 | 4890 | 344968 | 5457.15 | 0.00833344 | 1(Win) | true |
| Glaze | 2656.01 | 0.245172 | 3443.51ms | 94370 | 640 | 4.41705e+06 | 33884.8 | 1.15286 | 2(Loss) | true |
| simdjson (reflection) | 299.791 | 0.197166 | 7661.06ms | 94370 | 1280 | 4.48438e+08 | 300203 | 1.38198 | 3(Loss) | true |
