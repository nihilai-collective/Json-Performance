
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25379.4 | 0.121802 | 1772.62ms | 466906 | 2560 | 1.16909e+06 | 17544.8 | 0.271582 | 0.0973928 | 1(Win) | true |
| simdjson (ondemand) | 22821.4 | 0.121771 | 1957.92ms | 466906 | 4890 | 2.7604e+06 | 19511.3 | 0.0925504 | 0.108321 | 2(Loss) | true |
| Glaze | 2594.47 | 0.329287 | 8971.15ms | 466906 | 40 | 1.27753e+07 | 171625 | 0.0627379 | 0.954094 | 3(Loss) | true |
