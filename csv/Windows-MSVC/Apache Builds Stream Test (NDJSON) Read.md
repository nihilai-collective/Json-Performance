
----
### Apache Builds Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | 1028.2 | 0.864583 | 7333.16ms | 4212000 | 40 | 4.56351e+10 | 3.90672e+06 | 5.70404 | 2.40785 | -(Tie) | false |
| Jsonifier (generic) STATISTICAL TIE | 1011.7 | 1.00895 | 7426.79ms | 4212000 | 30 | 4.81427e+10 | 3.97041e+06 | 1.05336 | 2.44708 | 1(Tie) | true |
