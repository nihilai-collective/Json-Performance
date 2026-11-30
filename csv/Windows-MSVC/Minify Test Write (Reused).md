
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12584.1 | 0.0325422 | 3542.23ms | 466906 | 4890 | 648362 | 35384.1 | 0.00338965 | 0.241117 | 1(Win) | true |
| simdjson (ondemand) | 9014.5 | 0.0481386 | 4939.17ms | 466906 | 4890 | 2.76485e+06 | 49395.6 | 0.0096425 | 0.336972 | 2(Loss) | true |
| Glaze | 1904.99 | 0.0454112 | 5960.04ms | 466906 | 640 | 7.21073e+06 | 233742 | 0.0973016 | 1.59535 | 3(Loss) | true |
