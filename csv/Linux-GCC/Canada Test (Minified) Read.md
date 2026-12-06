
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 914.396 | 0.134835 | 7298.08ms | 2251027 | 40 | 4.00829e+08 | 2.34772e+06 | 0.239218 | 5.53748 | 26.9759 | 5.42501 | 0.0131381 | 0.0983678 | 6.95571e-05 | 1(Win) | true |
| simdjson (ondemand) | 874.785 | 0.0892616 | 7656.03ms | 2251027 | 80 | 3.83865e+08 | 2.45403e+06 | 0.0244169 | 5.78471 | 29.9609 | 5.32004 | 0.0123785 | 0.0998469 | 0.000233732 | 2(Loss) | true |
