
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2594.75 | 0.250479 | 798.166ms | 2158 | 40 | 157.874 | 793.15 | 0.153162 | 2.08441 | 6.91659 | 1.27016 | 0.000463392 | 6.95088e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 2226.34 | 0.321184 | 813.651ms | 2158 | 40 | 352.605 | 924.4 | 0.0757822 | 2.41152 | 8.00927 | 1.29935 | 0.00139018 | 9.26784e-05 | 1.15848e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2112.82 | 0.367636 | 817.003ms | 2158 | 1280 | 16414.4 | 974.069 | 0.168627 | 2.53313 | 8.84013 | 1.40964 | 0.00046846 | 6.91468e-05 | 1.12228e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1988.29 | 0.187385 | 825.312ms | 2158 | 80 | 300.956 | 1035.08 | 0.028975 | 2.73715 | 8.55514 | 1.34384 | 0.00124537 | 8.10936e-05 | 5.7924e-06 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1984.41 | 0.159735 | 820.577ms | 2158 | 320 | 878.188 | 1037.1 | 0.0641404 | 2.6952 | 9.70436 | 1.89666 | 0.000818177 | 0.000146258 | 6.66126e-05 | 4(Tie) | true |
