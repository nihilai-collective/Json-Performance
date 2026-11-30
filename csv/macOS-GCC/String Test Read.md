
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 927.189 | 0.366357 | 466.094ms | 4215 | 2560 | 645814 | 4335.4 | 3.08057 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 619.336 | 0.609524 | 663.038ms | 4215 | 640 | 1.00162e+06 | 6490.4 | 0.31945 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 595.34 | 2.47243 | 682.289ms | 4215 | 40 | 1.11474e+06 | 6752 | 0.285171 | 2(Tie) | true |
| simdjson (ondemand) | 441.623 | 1.29332 | 854.015ms | 4215 | 1280 | 1.77385e+07 | 9102.2 | 0.212682 | 4(Loss) | true |
