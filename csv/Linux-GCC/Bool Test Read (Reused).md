
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4544.3 | 0.154411 | 22.0574ms | 905 | 80 | 6.88038 | 189.925 | 0.718766 | 0.469227 | 1(Win) | true |
| Glaze | 3078.01 | 0.16543 | 38.936ms | 905 | 30 | 6.45517 | 280.4 | 1.17481 | 0.730571 | 2(Loss) | true |
| simdjson (reflection) | 1607.07 | 0.102304 | 56.7762ms | 905 | 80 | 24.1494 | 537.05 | 0.00465484 | 1.46366 | 3(Loss) | true |
| simdjson (ondemand) | 545.402 | 0.0244964 | 165.535ms | 905 | 320 | 48.0859 | 1582.46 | 0.44073 | 4.46191 | 4(Loss) | true |
