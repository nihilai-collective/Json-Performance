
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1951.49 | 0.202631 | 6179.18ms | 124597 | 320 | 4.87128e+06 | 60889.4 | 0.28052 | 1.26809 | 1(Win) | true |
| Jsonifier (two-stage) | 1737.24 | 0.0713517 | 6936.66ms | 124597 | 2560 | 6.09744e+06 | 68398.9 | 0.174239 | 1.42452 | 2(Loss) | true |
| Glaze | 1584.54 | 0.119437 | 7488.55ms | 124597 | 320 | 2.56706e+06 | 74990.2 | 0.0724327 | 1.56187 | 3(Loss) | true |
| simdjson (ondemand) | 1355.48 | 0.207269 | 8819.89ms | 124597 | 320 | 1.05644e+07 | 87662.4 | 0.0985874 | 1.82589 | 4(Loss) | true |
