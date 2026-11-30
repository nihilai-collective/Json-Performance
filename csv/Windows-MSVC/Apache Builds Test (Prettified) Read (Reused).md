
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1816.64 | 0.0295069 | 8260.53ms | 124597 | 4890 | 1.82152e+06 | 65409.2 | 0.0195699 | 1.67248 | 1(Win) | true |
| Glaze | 1572.52 | 0.070004 | 9313.65ms | 124597 | 1280 | 3.58163e+06 | 75563.6 | 0.0663322 | 1.93215 | 2(Loss) | true |
| Jsonifier (two-stage) | 1521.94 | 0.0278003 | 9553.54ms | 124597 | 4890 | 2.30369e+06 | 78074.5 | 0.0475756 | 1.99644 | 3(Loss) | true |
| simdjson (ondemand) | 1419.18 | 0.0547932 | 5094.14ms | 124597 | 2560 | 5.38808e+06 | 83727.9 | 0.0831151 | 2.14099 | 4(Loss) | true |
