
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1301.01 | 0.478011 | 6027.06ms | 5373214 | 40 | 1.41788e+10 | 3.9387e+06 | 1.60364 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1209.81 | 0.815571 | 6589.21ms | 5373214 | 30 | 3.57998e+10 | 4.23563e+06 | 2.86514 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1209.58 | 1.16572 | 6143.78ms | 5373214 | 40 | 9.75552e+10 | 4.23643e+06 | 1.44315 | 2(Tie) | true |
| simdjson (ondemand) | 1174.56 | 0.759274 | 6963.06ms | 5373214 | 40 | 4.38911e+10 | 4.36275e+06 | 3.35437 | 4(Loss) | true |
| Glaze | 1121.74 | 1.16365 | 6952.38ms | 5373214 | 30 | 8.47708e+10 | 4.56815e+06 | 0.364464 | 5(Loss) | true |
