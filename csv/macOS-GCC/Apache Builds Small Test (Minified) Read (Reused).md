
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1845.37 | 0.724766 | 181.018ms | 2632 | 2560 | 248795 | 1360.2 | 2.11712 | 1(Win) | true |
| Glaze | 1694.21 | 0.544693 | 180.422ms | 2632 | 4890 | 318455 | 1481.55 | 0.872863 | 2(Loss) | true |
| Jsonifier (two-stage) | 1486.13 | 1.27771 | 195.023ms | 2632 | 1280 | 596116 | 1689 | 1.33189 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1232.72 | 1.13201 | 249.54ms | 2632 | 1280 | 680072 | 2036.2 | 0.503455 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1215.41 | 0.539081 | 263.915ms | 2632 | 1280 | 158651 | 2065.2 | 0.845016 | 4(Tie) | true |
