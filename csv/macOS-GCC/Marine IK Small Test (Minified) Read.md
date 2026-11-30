
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 619.065 | 0.283781 | 774.49ms | 4604 | 2560 | 1.03706e+06 | 7092.5 | 0.740015 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 503.199 | 0.424273 | 886.839ms | 4604 | 320 | 438562 | 8725.6 | 0.156107 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 498.945 | 0.706515 | 898.456ms | 4604 | 320 | 1.23697e+06 | 8800 | 2.34375 | 2(Tie) | true |
| Glaze | 440.764 | 0.80573 | 1093.18ms | 4604 | 160 | 1.03076e+06 | 9961.6 | 0.288277 | 4(Loss) | true |
| simdjson (ondemand) | 302.597 | 0.619959 | 1402.45ms | 4604 | 2560 | 2.0716e+07 | 14510.1 | 0.0268706 | 5(Loss) | true |
