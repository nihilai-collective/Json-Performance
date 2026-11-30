
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 555.878 | 1.17635 | 6015.3ms | 2251027 | 40 | 8.25537e+10 | 3.8619e+06 | 3.84265 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 538.462 | 1.28157 | 5683.16ms | 2251027 | 40 | 1.04423e+11 | 3.98681e+06 | 0.598013 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 532.89 | 1.04187 | 5982.24ms | 2251027 | 40 | 7.04653e+10 | 4.0285e+06 | 0.841988 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 529.16 | 0.308198 | 6197.12ms | 2251027 | 30 | 4.68993e+09 | 4.05689e+06 | 0.124997 | 3(Tie) | true |
| Jsonifier (two-stage) | 474.088 | 0.828957 | 6230.77ms | 2251027 | 30 | 4.22697e+10 | 4.52816e+06 | 0.496538 | 5(Loss) | true |
