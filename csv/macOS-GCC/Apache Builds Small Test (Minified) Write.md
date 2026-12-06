
----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9893.99 | 2.48918 | 27.349ms | 2632 | 4890 | 195008 | 253.697 | 1.76355 | 1(Win) | true |
| simdjson (reflection) | 7426.62 | 2.00981 | 36.3259ms | 2632 | 4890 | 225636 | 337.983 | 1.80627 | 2(Loss) | true |
| Glaze | 3070.13 | 0.824035 | 83.3641ms | 2632 | 4890 | 221951 | 817.577 | 0.748872 | 3(Loss) | true |
