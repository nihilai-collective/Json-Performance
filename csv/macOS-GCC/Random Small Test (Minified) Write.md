
----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13112.3 | 1.97727 | 39.1201ms | 5094 | 4890 | 262424 | 370.493 | 1.67213 | 1(Win) | true |
| simdjson (reflection) | 9426.63 | 1.40595 | 54.0301ms | 5094 | 4890 | 256717 | 515.351 | 0.321299 | 2(Loss) | true |
| Glaze | 2282.9 | 1.86066 | 219.782ms | 5094 | 80 | 125421 | 2128 | 0.150602 | 3(Loss) | true |
