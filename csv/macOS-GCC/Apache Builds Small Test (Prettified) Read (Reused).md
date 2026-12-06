
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 2261.98 | 0.508449 | 172.058ms | 3370 | 4890 | 255203 | 1420.83 | 0.187835 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2261.73 | 0.513226 | 173.697ms | 3370 | 4890 | 260079 | 1420.98 | 0.183813 | 1(Tie) | true |
| Glaze | 2167.59 | 0.693143 | 175.566ms | 3370 | 2560 | 270391 | 1482.7 | 1.09778 | 3(Loss) | true |
| simdjson (reflection) | 1812.07 | 0.520985 | 207.069ms | 3370 | 2560 | 218576 | 1773.6 | 0.449035 | 4(Loss) | true |
| simdjson (ondemand) | 1760.84 | 0.692297 | 213.095ms | 3370 | 1280 | 204369 | 1825.2 | 0.24049 | 5(Loss) | true |
