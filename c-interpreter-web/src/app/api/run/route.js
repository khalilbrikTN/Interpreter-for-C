import { exec } from 'child_process';
import { writeFile, unlink } from 'fs/promises';
import { join } from 'path';

export async function POST(req) {
    try {
        const { code } = await req.json();
        if (!code) {
            return new Response(JSON.stringify({ error: 'No code provided' }), { status: 400 });
        }

        const filename = `temp_${Date.now()}_${Math.random().toString(36).substring(7)}.c-`;
        const tempFilePath = join(process.cwd(), '..', filename);
        const exePath = join(process.cwd(), '..', 'interpreter.exe');

        await writeFile(tempFilePath, code);

        return new Promise((resolve) => {
            exec(`"${exePath}" "${tempFilePath}"`, (error, stdout, stderr) => {
                unlink(tempFilePath).catch(console.error);

                if (error) {
                    resolve(new Response(JSON.stringify({ output: stdout, error: stderr || error.message }), { status: 200 }));
                } else {
                    resolve(new Response(JSON.stringify({ output: stdout, error: stderr }), { status: 200 }));
                }
            });
        });
    } catch (err) {
        return new Response(JSON.stringify({ error: err.message }), { status: 500 });
    }
}
