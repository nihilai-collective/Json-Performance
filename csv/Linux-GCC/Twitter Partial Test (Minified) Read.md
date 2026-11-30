
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8403.79 | 0.137627 | 6052.62ms | 466906 | 1280 | 6.80657e+06 | 52985.2 | 0.258923 | 0.599827 | 3.05582 | 0.404422 | 0.000995652 | 9.32669e-06 | 7.04271e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 8373.84 | 0.0299789 | 6057.06ms | 466906 | 4890 | 1.24266e+06 | 53174.7 | 0.060396 | 0.599742 | 3.05432 | 0.404071 | 0.000990529 | 1.10999e-05 | 9.0002e-06 | 2(Loss) | true |
| simdjson (ondemand) | 7001.48 | 0.0298847 | 7104.4ms | 466906 | 2560 | 924733 | 63597.4 | 0.0524498 | 0.718175 | 3.5922 | 0.370592 | 0.000883627 | 5.03648e-06 | 3.29379e-06 | 3(Loss) | true |
| simdjson (reflection) | 6894.73 | 0.171599 | 7248.16ms | 466906 | 40 | 491262 | 64582.2 | 0.135071 | 0.732651 | 3.56255 | 0.369444 | 0.00097525 | 7.81742e-06 | 7.01426e-06 | 4(Loss) | true |
| Glaze | 3199.41 | 0.0864176 | 7490.07ms | 466906 | 640 | 9.2577e+06 | 139174 | 0.115285 | 1.57187 | 6.4433 | 1.02723 | 0.00155639 | 3.85517e-06 | 1.98782e-06 | 5(Loss) | true |
