
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1002.53 | 0.439061 | 452.565ms | 4215 | 80 | 24793.8 | 4009.6 | 0.238854 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 645.098 | 0.339955 | 679.724ms | 4215 | 1280 | 574374 | 6231.2 | 1.50481 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 638.297 | 1.99995 | 619.704ms | 4215 | 40 | 634523 | 6297.6 | 0.539084 | 2(Tie) | true |
| simdjson (ondemand) | 461.466 | 0.245375 | 883.842ms | 4215 | 4890 | 2.23402e+06 | 8710.81 | 1.32753 | 4(Loss) | true |
