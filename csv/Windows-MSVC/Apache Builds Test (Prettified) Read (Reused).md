
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1512.36 | 0.119176 | 5025.3ms | 124597 | 1280 | 1.12226e+07 | 78569.4 | 0.108068 | 1.63652 | 1(Win) | true |
| simdjson (ondemand) | 1469.5 | 0.148314 | 5114.35ms | 124597 | 640 | 9.20483e+06 | 80860.6 | 0.0951615 | 1.68426 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1330.24 | 0.305516 | 5342.23ms | 124597 | 160 | 1.19163e+07 | 89325.6 | 0.422914 | 1.86057 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1324.93 | 0.312257 | 5660.97ms | 124597 | 160 | 1.25479e+07 | 89683.8 | 0.570961 | 1.86797 | 3(Tie) | true |
