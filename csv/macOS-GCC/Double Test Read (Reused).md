
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze STATISTICAL TIE | 938.267 | 0.46306 | 185.667ms | 1811 | 4890 | 355277 | 1840.74 | 2.67847 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 923.376 | 0.815148 | 187.31ms | 1811 | 4890 | 1.13674e+06 | 1870.42 | 0.920495 | 1(Tie) | true |
| simdjson (ondemand) | 299.18 | 1.27966 | 590.345ms | 1811 | 40 | 218285 | 5772.8 | 0.0739645 | 3(Loss) | true |
| simdjson (reflection) | 276.049 | 0.258827 | 636.47ms | 1811 | 4890 | 1.28231e+06 | 6256.5 | 1.04989 | 4(Loss) | true |
