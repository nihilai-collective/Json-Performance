
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5348.38 | 0.144899 | 8950.72ms | 466906 | 320 | 4.65687e+06 | 83254.4 | 0.344735 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5339.39 | 0.100856 | 8714.65ms | 466906 | 1280 | 9.05511e+06 | 83394.6 | 0.929235 | 1(Tie) | true |
| simdjson (reflection) | 4218.17 | 0.183899 | 6040.31ms | 466906 | 80 | 3.01482e+06 | 105562 | 0.13356 | 3(Loss) | true |
| simdjson (ondemand) | 3838.01 | 0.564218 | 6092.28ms | 466906 | 160 | 6.85585e+07 | 116018 | 1.40264 | 4(Loss) | true |
| Glaze | 2556.14 | 0.166654 | 9208.18ms | 466906 | 160 | 1.34847e+07 | 174198 | 2.21835 | 5(Loss) | true |
