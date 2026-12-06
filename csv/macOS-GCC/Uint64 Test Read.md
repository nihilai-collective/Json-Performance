
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1092.15 | 1.57584 | 104.927ms | 1213 | 320 | 89151.6 | 1059.2 | 0.301205 | 1(Win) | true |
| Glaze STATISTICAL TIE | 693.197 | 2.34396 | 154.833ms | 1213 | 160 | 244809 | 1668.8 | 0.477099 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 682.724 | 0.85035 | 180.751ms | 1213 | 1280 | 265728 | 1694.4 | 0.617577 | 2(Tie) | true |
| simdjson (ondemand) | 287.82 | 0.351781 | 441.932ms | 1213 | 160 | 31984.9 | 4019.2 | 0.0795545 | 4(Loss) | true |
