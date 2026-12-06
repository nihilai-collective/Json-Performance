
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7740.81 | 0.113744 | 5826.06ms | 466906 | 640 | 2.73984e+06 | 57523.2 | 0.0792096 | 1(Win) | true |
| simdjson (ondemand) | 7580.98 | 0.180579 | 6058.96ms | 466906 | 320 | 3.59991e+06 | 58736 | 0.016347 | 2(Loss) | true |
| Glaze | 1705.97 | 0.149834 | 6696.91ms | 466906 | 80 | 1.22358e+07 | 261011 | 0.264117 | 3(Loss) | true |
