
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1404.43 | 0.091383 | 1534.22ms | 11812 | 320 | 17191.9 | 8020.88 | 0.108933 | 3.68258 | 17.5625 | 3.23146 | 0.00390175 | 5.50288e-05 | 3.12183e-05 | 1(Win) | true |
| simdjson (ondemand) | 1129.34 | 0.0281123 | 1722.88ms | 11812 | 4890 | 38450.3 | 9974.67 | 0.164077 | 4.53918 | 19.1554 | 3.60252 | 0.00559919 | 2.54672e-05 | 6.14605e-06 | 2(Loss) | true |
