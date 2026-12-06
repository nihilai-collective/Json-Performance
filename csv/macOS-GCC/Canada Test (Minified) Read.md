
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 613.151 | 1.35581 | 5012.77ms | 2251027 | 40 | 9.01337e+10 | 3.50117e+06 | 3.23641 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 608.845 | 0.631976 | 5299.57ms | 2251027 | 30 | 1.4896e+10 | 3.52593e+06 | 3.68392 | 1(Tie) | true |
| Jsonifier (two-stage) | 574.896 | 0.376929 | 5661.72ms | 2251027 | 80 | 1.58486e+10 | 3.73415e+06 | 4.2201 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 541.669 | 1.11052 | 6006.23ms | 2251027 | 30 | 5.81124e+10 | 3.9632e+06 | 0.199627 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 541.107 | 1.14427 | 5473.89ms | 2251027 | 30 | 6.18261e+10 | 3.96733e+06 | 2.00087 | 4(Tie) | true |
