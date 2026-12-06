
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1456.13 | 0.0162624 | 6962.84ms | 94653 | 4890 | 496990 | 61991.7 | 0.153711 | 3.49651 | 15.4997 | 2.96046 | 0.00868646 | 1.11915e-05 | 6.90068e-06 | 1(Win) | true |
| simdjson (ondemand) | 1206.8 | 0.0308887 | 8194.17ms | 94653 | 640 | 341644 | 74799.3 | 0.05374 | 4.1945 | 16.6484 | 3.10646 | 0.0134028 | 1.34703e-05 | 8.93065e-06 | 2(Loss) | true |
