
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1371.4 | 0.112718 | 340.522ms | 4857 | 2560 | 37105.5 | 3377.58 | 0.157535 | 2.20335 | 1(Win) | true |
| Jsonifier (two-stage) | 1028.98 | 0.0764882 | 452.97ms | 4857 | 4890 | 57972.6 | 4501.55 | 0.123254 | 2.93857 | 2(Loss) | true |
| Glaze | 980.422 | 0.0997294 | 478.156ms | 4857 | 2560 | 56832.5 | 4724.49 | 0.0619722 | 3.08544 | 3(Loss) | true |
| simdjson (ondemand) | 758.731 | 0.0906553 | 614.451ms | 4857 | 2560 | 78412.7 | 6104.92 | 0.31382 | 3.99043 | 4(Loss) | true |
