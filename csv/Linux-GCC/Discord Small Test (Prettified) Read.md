
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2654.54 | 0.187036 | 963.33ms | 6701 | 80 | 1621.97 | 2407.41 | 0.269164 | 1.97363 | 7.44367 | 1.39875 | 0.000718176 | 1.49231e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2189.88 | 0.134463 | 1018.96ms | 6701 | 80 | 1231.77 | 2918.22 | 0.10205 | 2.38559 | 9.4265 | 1.50679 | 0.000886062 | 2.98463e-05 | 0 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2074.35 | 0.0702137 | 1034.32ms | 6701 | 1280 | 5989.24 | 3080.77 | 0.116228 | 2.48464 | 9.71557 | 1.57394 | 0.000580021 | 3.70747e-05 | 1.16587e-05 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2073.93 | 0.072188 | 1030.58ms | 6701 | 1280 | 6333.32 | 3081.38 | 0.0663071 | 2.51474 | 10.4132 | 2.10655 | 0.000293566 | 5.57286e-05 | 1.53895e-05 | 3(Tie) | true |
| simdjson (ondemand) | 1728.19 | 0.0475503 | 1095.3ms | 6701 | 4890 | 15118.6 | 3697.84 | 0.0656757 | 2.99352 | 10.7478 | 1.96254 | 0.00120722 | 6.20119e-05 | 2.72828e-05 | 5(Loss) | true |
