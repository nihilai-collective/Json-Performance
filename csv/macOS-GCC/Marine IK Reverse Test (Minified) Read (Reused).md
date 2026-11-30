
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 684.664 | 0.401246 | 9666.94ms | 1834197 | 80 | 8.40715e+09 | 2.55487e+06 | 3.1409 | 1(Win) | true |
| simdjson (reflection) | 618.047 | 1.26034 | 10104.2ms | 1834197 | 80 | 1.01792e+11 | 2.83025e+06 | 0.963212 | 2(Loss) | true |
| Jsonifier (two-stage) | 597.671 | 0.701829 | 5331.66ms | 1834197 | 80 | 3.37537e+10 | 2.92674e+06 | 0.70438 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 527.317 | 1.81623 | 5388.85ms | 1834197 | 40 | 1.45195e+11 | 3.31722e+06 | 3.38668 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 515.346 | 1.01661 | 6327.58ms | 1834197 | 30 | 3.57214e+10 | 3.39428e+06 | 0.0113119 | 4(Tie) | true |
