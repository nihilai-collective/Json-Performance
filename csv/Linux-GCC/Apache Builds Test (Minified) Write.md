
----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15999.5 | 0.042633 | 1311.29ms | 94653 | 160 | 925.692 | 5641.93 | 0.0212648 | 0.318376 | 1.28744 | 0.180375 | 8.8349e-05 | 4.9523e-06 | 2.31107e-06 | 1(Win) | true |
| simdjson (reflection) | 13622.6 | 0.0930946 | 1443.84ms | 94653 | 30 | 1141.62 | 6626.37 | 0.0080493 | 0.373538 | 2.03779 | 0.29568 | 0.000254262 | 4.22596e-06 | 0 | 2(Loss) | true |
| Glaze | 7786.59 | 0.0335704 | 1899.59ms | 94653 | 4890 | 74062.1 | 11592.8 | 0.0387777 | 0.642908 | 3.47115 | 0.569237 | 8.07794e-05 | 1.06924e-05 | 5.38832e-06 | 3(Loss) | true |
