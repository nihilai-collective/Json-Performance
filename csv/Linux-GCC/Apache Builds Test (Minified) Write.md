
----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20429.3 | 0.17161 | 444.266ms | 94653 | 4890 | 281162 | 4418.56 | 0.0944124 | 0.120372 | 1(Win) | true |
| simdjson (reflection) | 14095.4 | 0.0297468 | 686.826ms | 94653 | 80 | 290.323 | 6404.07 | 0.426804 | 0.174876 | 2(Loss) | true |
| Glaze | 5785.98 | 0.113389 | 1574.02ms | 94653 | 4890 | 1.53027e+06 | 15601.2 | 0.377358 | 0.427096 | 3(Loss) | true |
