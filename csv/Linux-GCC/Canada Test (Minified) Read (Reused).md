
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 981.657 | 0.138356 | 7973.55ms | 2251027 | 160 | 1.46474e+09 | 2.18686e+06 | 0.0871926 | 2.52197 | 1(Win) | true |
| Glaze STATISTICAL TIE | 867.167 | 0.114837 | 9056.95ms | 2251027 | 30 | 2.42462e+08 | 2.47559e+06 | 0.357724 | 2.85475 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 847.91 | 1.66082 | 8740.68ms | 2251027 | 40 | 7.0724e+10 | 2.53181e+06 | 0.763454 | 2.9198 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 809.977 | 0.119691 | 9431.31ms | 2251027 | 40 | 4.02532e+08 | 2.65038e+06 | 0.122307 | 3.05655 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 807.045 | 0.167295 | 9505.58ms | 2251027 | 160 | 3.16848e+09 | 2.66001e+06 | 1.51411 | 3.06766 | 4(Tie) | true |
