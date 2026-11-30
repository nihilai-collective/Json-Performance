
----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 788.875 | 1.37872 | 140.521ms | 1213 | 640 | 261600 | 1466.4 | 2.00334 | 1(Win) | true |
| simdjson (reflection) | 236.618 | 0.318321 | 501.886ms | 1213 | 4890 | 1.18431e+06 | 4888.92 | 0.0731849 | 2(Loss) | true |
| Glaze | 167.461 | 0.29937 | 749.705ms | 1213 | 2560 | 1.09484e+06 | 6907.9 | 0.137335 | 3(Loss) | true |
